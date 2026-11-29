#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common/utils.h"

size_t utf8_strlen(const char *s) {
    size_t count = 0;
    while (*s) {
        if ((*s & 0xC0) != 0x80)
            count++;
        s++;
    }
    return count;
}

char* malloc_printf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);

    if (n < 0)
        return NULL;

    char *buf = malloc((size_t)n + 1);
    if (!buf)
        return NULL;

    va_start(ap, fmt);
    vsnprintf(buf, (size_t)n + 1, fmt, ap);
    va_end(ap);

    return buf;
}

/*
    char *line = NULL;
    size_t len = 0;

    ssize_t nread = read_line(&line, &len, stdin);

    if (nread != -1) {
        printf("Read: %s", line);
    }

    free(line);
*/
int read_line(char **lineptr, size_t *n, FILE *stream) {
    if (!lineptr || !n || !stream) return -1;

    size_t size = (*lineptr && *n > 0) ? *n : 128;

    if (*lineptr == NULL) {
        *lineptr = malloc(size);
        if (!*lineptr) return -1;
        *n = size;
    }

    size_t len = 0;
    int c;

    while ((c = fgetc(stream)) != EOF) {
        if (len + 1 >= *n) {
            size_t new_size = *n * 2;
            char *tmp = realloc(*lineptr, new_size);
            if (!tmp) return -1;

            *lineptr = tmp;
            *n = new_size;
        }

        (*lineptr)[len++] = (char)c;

        if (c == '\n')
            break;
    }

    if (len == 0 && c == EOF)
        return -1;

    (*lineptr)[len] = '\0';
    return (int)len;
}

int str_split(char *str, char *tokens[], int size) {
    int count = 0;
    char *token = strtok(str, " \n");
    while (token != NULL && count < size) {
        tokens[count++] = token;
        token = strtok(NULL, " \n");
    }
    return count;
}

char **malloc_split(const char *str, size_t *out_count) {
    size_t capacity = 10;
    size_t count = 0;
    char **result = malloc(capacity * sizeof(char*));
    if (!result)
        return NULL;

    const char *start = str;

    while (*str) {
        // skip spaces
        while (*str == ' ') str++;

        if (*str == '\0') break;

        start = str;

        // find word end
        while (*str && *str != ' ') str++;

        size_t len = (size_t)(str - start);

        char *word = malloc(len + 1);
        if (!word)
            return NULL;
        memcpy(word, start, len);
        word[len] = '\0';

        if (count >= capacity) {
            capacity *= 2;
            char **tmp = realloc(result, capacity * sizeof(char*));
            if (!tmp)
                return NULL;
            result = tmp;
        }

        result[count++] = word;
    }

    *out_count = count;
    return result;
}
