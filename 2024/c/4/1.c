#include <stdio.h>


#define TARGET "XMAS"
#define DATA_PATH "../data/4.txt"
#define DIM 140


int linesearch(char grid[DIM][DIM], int i, int j, int di, int dj) {
    for (int k = 1; k < 4; k++) {
        i += di;
        j += dj;
        if (i < 0 || i >= DIM || j < 0 || j >= DIM || grid[i][j] != TARGET[k]) {
            return 0;
        }
    }
    return 1;
}

int search(char grid[DIM][DIM], int i, int j) {
    int s = 0;
    for (int di = -1; di < 2; di++) {
        for (int dj = -1; dj < 2; dj++) {
            if (di == 0 && dj == 0) {
                continue;
            }
            s += linesearch(grid, i, j, di, dj);
        }
    }
    return s;
}

int main() {
    char grid[DIM][DIM];
    char nl;

    int s = 0;

    FILE *fd = fopen(DATA_PATH, "r");

    for (int i = 0; i < DIM; i++) {
        fread(grid[i], DIM, 1, fd);
        fread(&nl, 1, 1, fd);
        if (nl != '\n') {
            printf("not a newline on line: %d", i);
            return 1;
        }
    }

    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            if (grid[i][j] == TARGET[0]) {
                s += search(grid, i, j);
            }
        }
    }
    printf("%d\n", s);

    fclose(fd);
    return 0;
}