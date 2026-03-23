#pragma once

#include <stddef.h>
#include <stdio.h>

char *read_file(FILE *file);
size_t fp_and_size(char *path, FILE **fp);
