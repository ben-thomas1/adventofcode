#include <stdio.h>
#include <stdlib.h>


// #define NROWS 6
// #define PATH "../data/test.txt"
#define NROWS 1000
#define PATH "../data/1.txt"
#define VAL_MAX 99999


void arr_print(int *arr, int n);
int compare(const void *a, const void *b);


int main() {
    FILE *fd = fopen(PATH, "r");
    
    int arr[NROWS];
    int counts[VAL_MAX] = { 0 };

    int idx;
    int sim_score = 0;


    for (int i = 0; i < NROWS; i++) {
        fscanf(fd, "%d %d", &arr[i], &idx);
        counts[idx]++;
    }

    for (int i = 0; i < NROWS; i++) {
        sim_score += arr[i] * counts[arr[i]];
    }

    printf("%d\n", sim_score);

    fclose(fd);
    return 0;
}


void arr_print(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int compare(const void *a, const void *b) {
    return *(int *)a - *(int *)b;
}
