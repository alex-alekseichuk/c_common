#pragma once
/**
 * Utility helpers: UTF-8 codepoint count, heap printf, line reading, token splitting.
 */

#include <stddef.h>
#include <stdio.h>
#include "common/common.h"

_BEGIN_EXTERN_C

COMMON_API size_t utf8_strlen(const char *s);
COMMON_API char* malloc_printf(const char *fmt, ...);

/*
    char *line = NULL;
    size_t len = 0;

    ssize_t nread = read_line(&line, &len, stdin);

    if (nread != -1) {
        printf("Read: %s", line);
    }

    free(line);
*/
COMMON_API int read_line(char **lineptr, size_t *n, FILE *stream);

COMMON_API int str_split(char *str, char *tokens[], int size);
COMMON_API char **malloc_split(const char *str, size_t *out_count);

_END_EXTERN_C
