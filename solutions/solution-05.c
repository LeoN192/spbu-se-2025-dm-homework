#include <stdio.h>
#include <stdlib.h>

int get_new_str(char* res_str, char* str, char** new_res_str,
     int len2, int rem_len, int index) {

    if (index == -1) {
        *new_res_str = res_str;
        return 0;
    }

    *new_res_str = malloc((size_t)(len2 - rem_len) * sizeof(char));

    for (int i = 0; i < len2 - rem_len - 1; i++) {
        (*new_res_str)[i] = res_str[i];
    }
    (*new_res_str)[len2 - rem_len - 1] = str[index];

    return 0;
}

int combinations(char* res_str, char* str,
     int len, int len2, int rem_len, int index) {

    char *new_res_str = NULL;
    get_new_str(res_str, str, &new_res_str, len2, rem_len, index);

    if (rem_len == 0) {
        for (int i = 0; i < len2; i++) {
            if (i != len2 - 1) {
                printf("%c ", new_res_str[i]);
            } else {
                printf("%c\n", new_res_str[i]);
            }
        }  
        free(new_res_str);
        return 0;
    }

    for (int i = index + 1; i < len - rem_len + 1; i++) {
        combinations(new_res_str, str, len, len2, rem_len - 1, i);
    }

    free(new_res_str);
    
    return 0;
}

int main() {
    int len, len2;
    if (scanf("%d%d", &len, &len2) != 2) {
        return 1;
    }

    char* res_str = NULL;
    char* str = malloc((size_t)len * sizeof(char));

    for (int i = 0; i < len; i++) {
        if (scanf(" %c", str + (size_t)i) != 1) {
            return 1;
        }
    }
    
    combinations(res_str, str, len, len2, len2, -1);

    free(str);
    
    return 0;
}