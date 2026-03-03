#include "test.h"

#include <dlfcn.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifdef __APPLE__
#define DYLIB_EXT ".dylib"
#else
#define DYLIB_EXT ".so"
#endif

static int load_and_run(const char *path, int *total_pass, int *total_fail) {
    void *handle = dlopen(path, RTLD_NOW);
    if (!handle) {
        fprintf(stderr, "dlopen(%s): %s\n", path, dlerror());
        return -1;
    }

    test_entry_fn fn = (test_entry_fn)dlsym(handle, "run_tests");
    if (!fn) {
        fprintf(stderr, "dlsym(%s, run_tests): %s\n", path, dlerror());
        dlclose(handle);
        return -1;
    }

    test_ctx_t ctx = {0};
    fn(&ctx);

    *total_pass += ctx.pass;
    *total_fail += ctx.fail;

    dlclose(handle);
    return 0;
}

static int has_suffix(const char *str, const char *suffix) {
    size_t slen = strlen(str);
    size_t xlen = strlen(suffix);
    return slen >= xlen && strcmp(str + slen - xlen, suffix) == 0;
}

static void scan_dir(const char *dir_path, int *total_pass, int *total_fail, int *loaded) {
    DIR *dir = opendir(dir_path);
    if (!dir) return;

    struct dirent *ent;
    while ((ent = readdir(dir)) != NULL) {
        if (ent->d_name[0] == '.') continue;

        char path[512];
        snprintf(path, sizeof(path), "%s/%s", dir_path, ent->d_name);

        struct stat st;
        if (stat(path, &st) != 0) continue;

        if (S_ISDIR(st.st_mode)) {
            scan_dir(path, total_pass, total_fail, loaded);
        } else if (has_suffix(ent->d_name, DYLIB_EXT)) {
            if (load_and_run(path, total_pass, total_fail) == 0)
                (*loaded)++;
        }
    }
    closedir(dir);
}

int main(int argc, char **argv) {
    printf("Advent of Code 2016 Tests\n");

    int total_pass = 0;
    int total_fail = 0;
    int loaded = 0;

    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            if (load_and_run(argv[i], &total_pass, &total_fail) == 0)
                loaded++;
        }
    } else {
        scan_dir("build/test", &total_pass, &total_fail, &loaded);
    }

    int total = total_pass + total_fail;
    printf("\n=== %d module(s) loaded ===\n", loaded);
    printf("%d passed, %d failed, %d total\n", total_pass, total_fail, total);

    return total_fail ? 1 : 0;
}
