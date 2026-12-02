// DAY 1 PART 2

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int counts[1000] = {0};
    
    char in[8];
    while (fgets(in, sizeof in, stdin) != NULL) {
        int id = atoi(in);
        counts[id] += 1;
    }
    
    int min1 = INT_MAX, idx1 = 0;
    int min2 = INT_MAX, idx2 = 0;
    int min3 = INT_MAX, idx3 = 0;
    for (int i = 0; i < 1000; ++i) {
        if (counts[i] == 0) continue;
        
        if (counts[i] < min1) {
            min3 = min2;
            idx3 = idx2;

            min2 = min1;
            idx2 = idx1;

            min1 = counts[i];
            idx1 = i;
        } else if (counts[i] < min2) {
            min3 = min2;
            idx3 = idx2;

            min2 = counts[i];
            idx2 = i;
        } else if (counts[i] < min3) {
            min3 = counts[i];
            idx3 = i;
        }
    }

    printf("%d\n", idx1 * idx2 * idx3);
    return 0;
}