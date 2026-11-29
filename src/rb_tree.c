#include "common/rb_tree.h"

typedef struct RbNode {
    RbNode *left;
    RbNode *right;
    RbNode *parent;
    unsigned char color;
} RbNode;

const RbNode RB_NIL = {
    .left=NULL,
    .right=NULL,
    .parent=NULL,
    .color=RB_BLACK
};

// color of a node pointer that may be &RB_NIL (whose children are NULL);
// the NIL sentinel and its descendants count as black, per CLRS
#define RB_COLOR(n) ((n) == &RB_NIL || (n) == NULL ? RB_BLACK : (n)->color)

typedef struct RbTree {
    Allocator *alloc;
    cmp_fn cmp;
    RbNode *root;
} RbTree;

static void left_rotate(void *tree, void *node) {
    RbTree *t = tree;
    RbNode *x = node;
    RbNode *y = x->right;
    x->right = y->left;

    if (y->left != &RB_NIL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == &RB_NIL)
        t->root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

static void right_rotate(void *tree, void *node) {
    RbTree *t = tree;
    RbNode *y = node;
    RbNode *x = y->left;
    y->left = x->right;

    if (x->right != &RB_NIL)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == &RB_NIL)
        t->root = x;
    else if (y == y->parent->right)
        y->parent->right = x;
    else
        y->parent->left = x;

    x->right = y;
    y->parent = x;
}

void rb_insert_fixup_impl(void *tree, void *node) {
    RbTree *t = tree;
    RbNode *z = node;
    while (z->parent->color == RB_RED) {
        if (z->parent == z->parent->parent->left) {
            RbNode *y = z->parent->parent->right; // uncle

            if (y->color == RB_RED) { // case 1
                z->parent->color = RB_BLACK;
                y->color = RB_BLACK;
                z->parent->parent->color = RB_RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) { // case 2
                    z = z->parent;
                    left_rotate(t, z);
                }
                // case 3
                z->parent->color = RB_BLACK;
                z->parent->parent->color = RB_RED;
                right_rotate(t, z->parent->parent);
            }
        } else {
            RbNode *y = z->parent->parent->left;

            if (y->color == RB_RED) {
                z->parent->color = RB_BLACK;
                y->color = RB_BLACK;
                z->parent->parent->color = RB_RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    right_rotate(t, z);
                }
                z->parent->color = RB_BLACK;
                z->parent->parent->color = RB_RED;
                left_rotate(t, z->parent->parent);
            }
        }
    }
    t->root->color = RB_BLACK;
}

static RbNode *tree_minimum(RbTree *t, RbNode *x) {
    (void)t;
    while (x->left != &RB_NIL)
        x = x->left;
    return x;
}

static void rb_transplant(RbTree *t, RbNode *u, RbNode *v) {
    if (u->parent == &RB_NIL)
        t->root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;

    if (v != &RB_NIL)
        v->parent = u->parent;
}

// hole: the node whose child slot holds x when x == &RB_NIL
// (the logical parent of the hole left by the deletion)
static void rb_delete_fixup(RbTree *t, RbNode *x, RbNode *hole) {
    while (x != t->root && x->color == RB_BLACK) {
        RbNode *p = (x == &RB_NIL) ? hole : x->parent;

        if (x == p->left) {
            RbNode *w = p->right; // brother

            if (w->color == RB_RED) { // case 1
                w->color = RB_BLACK;
                p->color = RB_RED;
                left_rotate(t, p);
                w = p->right;
            }

            if (RB_COLOR(w->left) == RB_BLACK && RB_COLOR(w->right) == RB_BLACK) { // case 2
                if (w != &RB_NIL)
                    w->color = RB_RED;
                x = p;
            } else {
                if (RB_COLOR(w->right) == RB_BLACK) { // case 3
                    w->left->color = RB_BLACK;
                    w->color = RB_RED;
                    right_rotate(t, w);
                    w = p->right;
                }

                // case 4
                w->color = p->color;
                p->color = RB_BLACK;
                if (w->right != &RB_NIL)
                    w->right->color = RB_BLACK;
                left_rotate(t, p);
                x = t->root;
            }
        } else {
            RbNode *w = p->left;

            if (w->color == RB_RED) {
                w->color = RB_BLACK;
                p->color = RB_RED;
                right_rotate(t, p);
                w = p->left;
            }

            if (RB_COLOR(w->right) == RB_BLACK && RB_COLOR(w->left) == RB_BLACK) {
                if (w != &RB_NIL)
                    w->color = RB_RED;
                x = p;
            } else {
                if (RB_COLOR(w->left) == RB_BLACK) {
                    w->right->color = RB_BLACK;
                    w->color = RB_RED;
                    left_rotate(t, w);
                    w = p->left;
                }

                w->color = p->color;
                p->color = RB_BLACK;
                if (w->left != &RB_NIL)
                    w->left->color = RB_BLACK;
                right_rotate(t, p);
                x = t->root;
            }
        }
    }
    if (x != &RB_NIL)
        x->color = RB_BLACK;
}

void rb_delete_impl(void *tree, void *node) {
    RbTree *t = tree;
    RbNode *z = node;
    RbNode *y = z;
    unsigned char y_original_color = y->color;
    RbNode *x;
    RbNode *hole;

    // when z is removed, its child (x) or NIL takes z's slot, so the
    // logical parent of that position is z's parent (or z itself, when
    // a successor y takes z's slot and x = y->right)
    if (z->left == &RB_NIL) {
        hole = z->parent;
        x = z->right;
        rb_transplant(t, z, z->right);
    } else if (z->right == &RB_NIL) {
        hole = z->parent;
        x = z->left;
        rb_transplant(t, z, z->left);
    } else {
        y = tree_minimum(t, z->right); // successor
        y_original_color = y->color;
        x = y->right;
        // where the hole ends up: y's own right slot when y took z's place
        // directly (y was z's right child), otherwise the slot y left in
        // its old parent
        hole = (y->parent == z) ? y : y->parent;

        if (y->parent == z && x != &RB_NIL)
            x->parent = y;
        else {
            rb_transplant(t, y, y->right);
            y->right = z->right;
            if (y->right != &RB_NIL)
                y->right->parent = y;
        }

        rb_transplant(t, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    if (y_original_color == RB_BLACK)
        rb_delete_fixup(t, x, hole);
}

static void rb_node_free(RbTree *tree, const RbNode *node)
{
    if (node->left != &RB_NIL)
    {
        rb_node_free(tree, node->left);
        FREE(tree->alloc, node->left);
    }
    if (node->right != &RB_NIL)
    {
        rb_node_free(tree, node->right);
        FREE(tree->alloc, node->right);
    }
}

void rb_free(void *tree) {
    RbTree *t = tree;
    if (t->root != &RB_NIL)
    {
        rb_node_free(t, t->root);
        FREE(t->alloc, t->root);
    }
}
