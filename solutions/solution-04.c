#include <stdio.h>
#include <stdlib.h>

int get_new_str(char* res_str, char* rem_str, char** new_res_str,
     char** new_rem_str, int len, int rem_len, int index) {

    if (index == -1) {
        *new_res_str = res_str;
        *new_rem_str = rem_str;
        return 0;
    }

    *new_res_str = malloc((size_t)(len - rem_len) * sizeof(char));
    if (rem_len != 0) {
        *new_rem_str = malloc((size_t)rem_len * sizeof(char));
    }

    int j = 0;
    for (int i = 0; i < rem_len + 1; i++) {
        if (i != index) {
            (*new_rem_str)[j++] = rem_str[i];
        }
    }

    for (int i = 0; i < len - rem_len - 1; i++) {
        (*new_res_str)[i] = res_str[i];
    }
    (*new_res_str)[len - rem_len - 1] = rem_str[index];

    return 0;
}

int permutations(char* res_str, char* rem_str,
     int len, int rem_len, int index) {

    char* new_res_str = NULL, *new_rem_str = NULL;
    get_new_str(res_str, rem_str, &new_res_str, &new_rem_str, len, rem_len, index);

    if (rem_len == 0) {
        for (int i = 0; i < len; i++) {
            if (i != len - 1) {
                printf("%c ", new_res_str[i]);
            } else {
                printf("%c\n", new_res_str[i]);
            }
        }
        free(new_res_str);
        return 0;
    }

    for (int i = 0; i < rem_len; i++) {
        permutations(new_res_str, new_rem_str, len, rem_len - 1, i);
    }

    free(new_res_str), free(new_rem_str);
    
    return 0;
}

int main() {
    int len;
    if (scanf("%d", &len) != 1) {
        return 1;
    }

    char* res_str = NULL;
    char* rem_str = malloc((size_t)len * sizeof(char));
    
    for (int i = 0; i < len; i++) {
        if (scanf(" %c", rem_str + (size_t)i) != 1) {
            return 1;
        }
    }

    permutations(res_str, rem_str, len, len, -1);

    return 0;
}