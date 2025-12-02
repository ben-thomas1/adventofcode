#include <stdio.h>
#include <stdlib.h>


int mod(int a, int b) {
    int r = a % b;
    return r < 0 ? r + b : r;
}

int main() {
    int dial = 50;
    char dir;
    unsigned int val;
    unsigned int count = 0;

    while (scanf("%c%u\n", &dir, &val) > 0) {
        switch (dir) {
        case 'R':
            dial += val;
            break;
        case 'L':
            dial -= val;
            break;
        default:
            return 1;
        }
        dial = mod(dial, 100);
        if (dial == 0) {
            count += 1;
        }
    }
    printf("%d\n", count);
    return 0;
}
