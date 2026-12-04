#include <stdio.h>
#include <string.h>

int main(void) {
    int total_len = 0;
    char barcode[16];
    while (fgets(barcode, sizeof barcode, stdin) != NULL) {
        int len = strlen(barcode);
        if (len == 0) continue;

        if (barcode[len - 1] == '\n') barcode[--len] = '\0';
        if (len == 0) continue;

        
        // rid of leading marks
        char *trim = barcode;
        while (*trim == '?') ++trim;

        len = strlen(trim);
        if (len == 0) {
            ++total_len;
            continue;
        }

        // rid of trailing marks
        while (trim[len - 1] == '?') --len;


        char inst[16];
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

        total_len += i_len;
    }

    printf("%d\n", total_len);
    return 0;
}