// DAY 1 PART 2
// I will fix these don't worry

#include <stdio.h>
#include <stdlib.h>

#define ARR_INITIAL_CAP (64)

typedef struct IntArr {
    int *data;
    size_t len, cap;
} IntArr;

int arr_push(IntArr *arr, int val) {
    if (arr->data == NULL) {
        arr->data = malloc(ARR_INITIAL_CAP * sizeof *arr->data);
        if (arr->data == NULL) return -1;
        arr->len = 0;
        arr->cap = ARR_INITIAL_CAP;
    }
    
    while (arr->len >= arr->cap) {
        int *re_data = realloc(arr->data, arr->cap * 2 * sizeof *arr->data);
        if (re_data == NULL) return -1;
        arr->data = re_data;
        arr->cap *= 2;
    }
    
    arr->data[arr->len++] = val;
}

// this frees ONLY the internal data
// if the IntArr itself is heap allocated, it must still be seperately freed
void arr_free(IntArr *arr) {
    free(arr->data);
    arr->data == NULL;
}

int main(void) {
    IntArr ids = {0};
    int num_map[10000] = {0};
    
    char in[8];
    while (fgets(in, sizeof in, stdin) != NULL) {
        int id = atoi(in);
        arr_push(&ids, id);
    }
    
    for (int i = 0; i < ids.len; ++i) {
        num_map[ids.data[i]] += 1;
    }
    
    int max1 = 999999, idx1 = 0;
    for (int i = 0; i < 10000; ++i) {
        if (num_map[i] && num_map[i] < max1) {
            max1 = num_map[i];
            idx1 = i;
        }
    }
    num_map[idx1] = 0;
    
    int max2 = 999999, idx2 = 0;
    for (int i = 0; i < 10000; ++i) {
        if (num_map[i] && num_map[i] < max2) {
            max2 = num_map[i];
            idx2 = i;
        }
    }
    num_map[idx2] = 0;
    
    int max3 = 999999, idx3 = 0;
    for (int i = 0; i < 10000; ++i) {
        if (num_map[i] && num_map[i] < max3) {
            max3 = num_map[i];
            idx3 = i;
        }
    }
    num_map[idx3] = 0;
    
    printf("%d\n", idx1 * idx2 * idx3);
    
    arr_free(&ids);
    return 0;
}