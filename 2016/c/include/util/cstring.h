/*
 * Provides length-counted strings & string slices.
 */

#ifndef __CSTRING_H
#define __CSTRING_H

#include <stdlib.h>

typedef struct _cstring {
    char *data;
    size_t len;
    size_t cap;
} cstring_t;

typedef struct _cstr {
    char *data;
    size_t len;
} cstr_t;


cstring_t cstring_from_ptr(char *s);
cstring_t CSTRING(char *s);
void cstring_free(cstring_t *cs);

int cstring_extend(cstring_t *s, size_t n);
int cstring_push_str(cstring_t *s, cstr_t *str);
int cstring_push_char(cstring_t *s, char c);
void cstring_print(cstr_t s);

cstr_t next_whitespace_token(cstr_t *str);
cstr_t cstring_to_cstr(cstring_t *s);
int cstr_to_int(cstr_t str);

#endif // __CSTRING_H
