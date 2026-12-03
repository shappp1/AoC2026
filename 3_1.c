#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAP_AT(x, y) map[(x) + 256 * (y)]

int main(void) {
    // assuming max input size of 256 * 256 = 65536
    uint8_t *map = malloc(0x10000);
    int side_len = 0;

    int idx = 0, cc;
    while ((cc = getchar()) != EOF) {
        char c = (char)cc;
        if (c == '\n') {
            // should be fine idk
            if (side_len == 0) side_len = idx;

            idx = 256 * (1 + idx / 256);
            continue;
        }

        if (idx > 0xFFFF) break;
        map[idx++] = c == '#';
    }

    int count = 0;
    for (int i = 0; i < side_len; ++i) {
        for (int j = 0; j < side_len; ++j) {
            if (MAP_AT(j, i)) {
                for (int k = j + 1; k < side_len; ++k) {
                    int l = i + k - j;
                    if (l < side_len && MAP_AT(k, i) && MAP_AT(j, l) && MAP_AT(k, l)) {
                        ++count;
                    }
                }
            }
        }
    }

    printf("%d\n", count);

    free(map);
    return 0;
}