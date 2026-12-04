#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char *barcode = malloc(0x10000);
    int len = 0;
    int cc;
    while ((cc = getchar()) != EOF) {
        if (len >= 0xFFFF) break;

        char c = (char)cc;
        if (c == 'r' || c == 'o' || c == 'y' || c == 'g' || c == 'b' || c == 'v' || c == '?') {
            barcode[len++] = c;
        }
    }
    barcode[len] = '\0';
    
    // rid of leading marks
    char *trim = barcode;
    while (*trim == '?') ++trim;

    len = strlen(trim);
    if (len == 0) {
        free(barcode);
        printf("0\n");
        return 0;
    }

    // rid of trailing marks
    while (trim[len - 1] == '?') --len;


    char *inst = malloc(0x10000);
    int i_len = len;
    for (int try_len = 1; try_len < len; ++try_len) {
        strcpy(inst, trim);
        int success = 1;
        for (int i = 0; i < try_len; ++i) {
            int idx = i;
            while ((idx += try_len) < len) {
                if (inst[i] == '?' && inst[idx] != '?') inst[i] = inst[idx];
                
                if (inst[i] != '?' && inst[idx] != '?' && inst[i] != inst[idx]) {
                    success = 0;
                    break;
                }
            }
            if (!success) break;
        }

        if (success) {
            i_len = try_len;
            break;
        }
    }

    printf("%d\n", i_len);
    free(inst);
    free(barcode);
    return 0;
}