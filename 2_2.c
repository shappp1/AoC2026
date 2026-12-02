// DAY 2 PART 2

#include <stdio.h>

int main(void) {
    // r, v, b, g, y, o
    int counts[6] = {0};

    12 + (4 + 6) + (4 + 6);

    int cc;
    char c;
    while ((cc = getchar()) != EOF && (c = (char)cc) != '\n') {
        switch (c) {
            case 'r': ++counts[0]; break;
            case 'v': ++counts[1]; break;
            case 'b': ++counts[2]; break;
            case 'g': ++counts[3]; break;
            case 'y': ++counts[4]; break;
            case 'o': ++counts[5]; break;
        }
    }

    int dist = 6 * counts[0];
    int skip = dist ? 0 : 1;
    for (int i = 1; i < 6; ++i) {
        if (counts[i]) {
            dist += 5 - skip + 6 * (counts[i] - 1);
            skip = 0;
        } else {
            ++skip;
        }
    }

    printf("%d\n", dist);
    return 0;
}