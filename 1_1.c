// DAY 1 PART 1

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int counts[1000] = {0};
    
    char in[8];
    while (fgets(in, sizeof in, stdin) != NULL) {
        int id = atoi(in);
        counts[id] += 1;
    }
    
    int max1 = 0, idx1 = 0;
    int max2 = 0, idx2 = 0;
    int max3 = 0, idx3 = 0;
    for (int i = 0; i < 1000; ++i) {
        if (counts[i] == 0) continue;
        
        if (counts[i] > max1) {
            max3 = max2;
            idx3 = idx2;

            max2 = max1;
            idx2 = idx1;

            max1 = counts[i];
            idx1 = i;
        } else if (counts[i] > max2) {
            max3 = max2;
            idx3 = idx2;

            max2 = counts[i];
            idx2 = i;
        } else if (counts[i] > max3) {
            max3 = counts[i];
            idx3 = i;
        }
    }

    printf("%d\n", idx1 * idx2 * idx3);
    return 0;
}