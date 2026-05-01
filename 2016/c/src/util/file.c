#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "util/file.h"


size_t read_file(FILE *file, u8 **data) {
    if (!file) {
        *data = NULL;
        return 0;
    }

    struct stat st;
    if (fstat(fileno(file), &st) != 0) {
        *data = NULL;
        return 0;
    }
    size_t size = st.st_size;
    printf("read %ld bytes\n", size);

    u8 *content = malloc(size + 1);
    if (!content) {
        fclose(file);
        return 0;
    }

    fread(content, 1, size, file);
    content[size] = '\0';
    *data = content;
    return size;
}

size_t fp_and_size(char *path, FILE **fp) {
    struct stat st;
    *fp = fopen(path, "r");
    if (fstat(fileno(*fp), &st) != 0) return 0;
    return st.st_size;
}
