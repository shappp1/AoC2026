// DAY 2 PART 1

#include <stdio.h>

int main(void) {
    const char COLORS[] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int dist = 0;

    int cc;
    char c;
    // work of art right here vvvvv
    while ((cc = getchar()) != EOF && (c = (char)cc) != '\n') {
        while (COLORS[++dist % 6] != c);
    }

    printf("%d\n", dist);
    return 0;
}