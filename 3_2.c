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
            if (!MAP_AT(j, i)) continue;

            for (int k = i; k < side_len; ++k) {
                for (int l = j + 1; l < side_len; ++l) {
                    if (!MAP_AT(l, k)) continue;

                    int dx = l - j, dy = k - i;
                    int bottom_x = l - dy;
                    int bottom_y = k + dx;
                    if (bottom_x < 0 || bottom_y >= side_len) continue;

                    int left_x = bottom_x - dx;
                    int left_y = bottom_y - dy;
                    if (left_x < 0) continue;

                    if (MAP_AT(bottom_x, bottom_y) && MAP_AT(left_x, left_y)) ++count;
                }
            }
        }
    }

    printf("%d\n", count);

    free(map);
    return 0;
}