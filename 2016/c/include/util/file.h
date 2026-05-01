#ifndef FILE_H
#define FILE_H

#include "types.h"

#include <stddef.h>
#include <stdio.h>

size_t read_file(FILE *file, u8 **data);
size_t fp_and_size(char *path, FILE **fp);

#endif // FILE_H
