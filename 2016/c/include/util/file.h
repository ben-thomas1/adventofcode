#ifndef FILE_H
#define FILE_H

#include <bstd/types.h>

#include <stddef.h>
#include <stdio.h>

/*
 * Local reimplementation of the old bstd util/file helpers. bstd removed these
 * in favour of the new fs API (b_fs_read_file, path-based + b_str). The AoC
 * harness hands each part an already-open FILE*, so we keep the FILE*-based
 * helpers locally. New code should move to <bstd/fs/fs.h>.
 */
size_t read_file(FILE *file, u8 **data);
size_t fp_and_size(char *path, FILE **fp);

#endif // FILE_H
