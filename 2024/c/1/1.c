#include <stdio.h>
#include <stdlib.h>


// #define NROWS 6
// #define PATH "../data/test.txt"
#define NROWS 1000
#define PATH "../data/1.txt"


void arr_print(int *arr, int n);
int compare(const void *a, const void *b);


int main() {
    FILE *fd = fopen(PATH, "r");
    
    int arr1[NROWS];
    int arr2[NROWS];

    int sum = 0;


    for (int i = 0; i < NROWS; i++) {
        fscanf(fd, "%d %d", &arr1[i], &arr2[i]);
    }

    qsort(arr1, NROWS, sizeof(int), compare);
    qsort(arr2, NROWS, sizeof(int), compare);

    for (int i = 0; i < NROWS; i++) {
        sum += abs(arr1[i] - arr2[i]);
    }

    printf("%d\n", sum);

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
