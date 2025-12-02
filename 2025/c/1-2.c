#include <stdio.h>
#include <stdlib.h>


int main() {
    int dial = 50;
    char dir;
    unsigned int val;
    int crosses;
    unsigned int count = 0;

    while (scanf("%c%u\n", &dir, &val) > 0) {
        switch (dir) {
        case 'R':
            crosses = (dial + val) / 100;
            dial    = (dial + val) % 100;
            break;
        case 'L':
            if (dial == 0) {
                crosses = val / 100;
            } else {
                if (val < dial) {
                    crosses = 0;
                } else {
                    crosses = 1 + (val - dial) / 100;
                }
                dial = (dial - val) % 100;
            }
            break;
        default:
            return 1;
        }
        count += crosses;
    }
    printf("%d\n", count);
    return 0;
}
