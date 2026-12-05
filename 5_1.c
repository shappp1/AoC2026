#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

// returns number between 0-9999
int solve(int start, const char *button) {
    int result = start;

    switch (button[1]) {
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9': {
        if (button[2] == '-') {
            char buffer[32];
            snprintf(buffer, 32, "%d\n", result);
            for (int i = 0; i < strlen(buffer); ++i) {
                if (buffer[i] == button[1]) buffer[i] = button[4];
            }
            result = atoi(buffer);
        } else {
            result = 10 * result + (button[1] - '0');
        }
        break;
    }

    case '*':
        result *= button[2] - '0';
        break;

    case '/':
        result /= button[2] - '0';
        break;

    case 'o': {
        char buffer[32];
        snprintf(buffer, 32, "%o", result);
        result = atoi(buffer);
        break;
    }

    case 'b':
        result /= 10;
        break;
    }

    return (result > 9999) ? start : result;
}

void walk_tree(uint8_t *seen_map, char **buttons, int len, int val, int depth) {
    if (depth > 3) return;

    seen_map[val] = 1;

    for (int i = 0; i < len; ++i) {
        walk_tree(seen_map, buttons, len, solve(val, buttons[i]), depth + 1);
    }
}

int main(void) {
    char in_buffer[256];
    fgets(in_buffer, 256, stdin);
    int len = strlen(in_buffer);
    if (in_buffer[len - 1]) in_buffer[--len] = '\0';

    char *buttons[32];
    len = 0;

    char *button = strtok(in_buffer, " ");
    while (button != NULL && len < 32) {
        buttons[len++] = button;
        button = strtok(NULL, " ");
    }

    uint8_t seen_map[10000] = {0};
    walk_tree(seen_map, buttons, len, 0, 0);

    int sum = 0;
    for (int i = 0; i < 10000; ++i) {
        if (seen_map[i]) {
            sum += i;
        }
    }

    printf("%d\n", sum);
    return 0;
}