#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "util/file.h"


char *read_file(FILE *file) {
    if (!file) return NULL;

    struct stat st;
    if (fstat(fileno(file), &st) != 0) return NULL;
    long size = st.st_size;
    printf("read %ld bytes\n", size);

    char *content = malloc(size + 1);
    if (!content) {
        fclose(file);
        return NULL;
    }

    fread(content, 1, size, file);
    content[size] = '\0';

    return content;
}

size_t fp_and_size(char *path, FILE **fp) {
    struct stat st;
    *fp = fopen(path, "r");
    if (fstat(fileno(*fp), &st) != 0) return 0;
    return st.st_size;
}
