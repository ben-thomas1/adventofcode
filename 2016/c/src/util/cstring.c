#include <stdio.h>
#include <stdint.h>

#include "util/cstring.h"


void cstring_free(cstring_t *cs) {
    free(cs->data);
    cs->len = 0;
    cs->cap = 0;
}

cstring_t cstring_from_ptr(char *s) {
    if (s == NULL) {
        return (cstring_t) { .data = NULL, .len = 0, .cap = 0 };
    }
    char *runner = s;
    size_t count = 0;
    while (*runner++ != '\0') {
        count++;
    };
    cstring_t cs = { .data = s, .len = count, .cap = count + 1 };
    return cs;
}

cstring_t CSTRING(char *s) {
    if (s == NULL) {
        return (cstring_t) { .data = NULL, .len = 0, .cap = 0 };
    }
    char *runner = s;
    size_t count = 0;
    while (*runner++ != '\0') {
        count++;
    };
    // Allocate space for string + null terminator
    char *data = runner = malloc((count + 1) * sizeof(char));
    if (data == NULL) {
        return (cstring_t) { .data = NULL, .len = 0, .cap = 0 };
    }
    for (size_t i = 0; i < count; i++) {
        *runner++ = *s++;
    };
    *runner = '\0'; // Add null terminator
    cstring_t cs = { .data = data, .len = count, .cap = count + 1 };
    return cs;
}

cstr_t cstring_to_cstr(cstring_t *s) {
    if (s == NULL) {
        return (cstr_t) { .data = NULL, .len = 0 };
    }
    cstr_t str = { .data = s->data, .len = s->len };
    return str;
}

int cstring_extend(cstring_t *s, size_t n) {
    if (s == NULL) {
        return 0;
    }
    if (n == 0) n = 1;
    char *ptr = realloc(s->data, n * sizeof(char));
    if (ptr == NULL) {
        return 0;
    };
    s->data = ptr;
    s->cap = n;
    return 1;
}

int cstring_push_str(cstring_t *s, cstr_t *str) {
    if (s == NULL || str == NULL) {
        return 0;
    }
    size_t new_len = s->len + str->len;
    if (new_len > s->cap) {
        // Handle cap == 0 case
        size_t new_cap = s->cap == 0 ? (new_len > 8 ? new_len : 8) :
                         (new_len > s->cap * 2 ? new_len : s->cap * 2);
        if (!cstring_extend(s, new_cap)) {
            return 0;
        }
    };
    char *to = s->data + s->len;
    char *from = str->data;
    for (size_t i = 0; i < str->len; i++) {
        *to++ = *from++;
    };
    s->len = new_len;
    return 1;
}

int cstring_push_char(cstring_t *s, char c) {
    if (s == NULL) {
        return 0;
    }
    if (s->len >= s->cap) {
        // Handle cap == 0 case
        size_t new_cap = s->cap == 0 ? 8 : s->cap * 2;
        if (!cstring_extend(s, new_cap)) {
            return 0;
        };
    };
    s->data[s->len++] = c;
    return 1;
}

void cstring_print(cstr_t s) {
    if (s.data == NULL) {
        printf("(null)\n");
        return;
    }
    // for (size_t i = 0; i < s->len; i++) {
    //     printf("%c", s->data[i]);
    // };
    // printf("\n");
    fwrite(s.data, s.len, 1, stdout);
    printf("\n");
}

int is_whitespace(char c) {
    return (c == ' ') || (c == '\t') || (c == '\n');
}

int cstr_to_int(cstr_t str) {
    int num = 0;
    for (size_t i = 0; i < str.len; i++) {
        if (str.data[i] < '0' || str.data[i] > '9') {
            return 0;
        };
        num *= 10;
        num += str.data[i] - '0';
    }
    return num;
}

cstr_t next_whitespace_token(cstr_t *str) {
    if (str == NULL || str->data == NULL) {
        return (cstr_t) { .data = NULL, .len = 0 };
    }

    size_t start = 0;
    size_t end;

    // Skip leading whitespace with bounds checking
    while (start < str->len && is_whitespace(str->data[start])) {
        start++;
    };

    // If we reached the end, no token found
    if (start >= str->len) {
        return (cstr_t) { .data = NULL, .len = 0 };
    }

    // Find end of token with bounds checking
    end = start;
    while (end < str->len && !is_whitespace(str->data[end])) {
        end++;
    };

    return (cstr_t){ .data = str->data + start, .len = end - start };
}
