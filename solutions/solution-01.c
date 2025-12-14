#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int reflexive(char* elements, char* rel, int el_num, int rel_num) {
    for (int i = 0; i < el_num; i++) {
        int flag = 0;
        for (int j = 0; j < 2 * rel_num; j += 2) {
            if (rel[j] == rel[j + 1] && rel[j] == elements[i]) {
                flag = 1;
            }
        }
        if (!flag) {
            printf("*");
            return 0;
        }
    }
    
    printf("R");
    return 0;
}

int symmetric(char* rel, int rel_num) {
    for (int i = 0; i < 2 * rel_num; i += 2) {
        int flag = 0;
        for (int j = 0; j < 2 * rel_num; j += 2) {
            if (rel[j] == rel[i + 1] && rel[j + 1] == rel[i]) {
                flag = 1;
            }
        }
        if (!flag) {
            printf("*");
            return 0;
        }
    }
    
    printf("S");
    return 0;
}

int transitive(char* rel, int rel_num) {
    for (int i = 0; i < 2 * rel_num; i += 2) {
        for (int j = 0; j < 2 * rel_num; j += 2) {
            if (rel[j] == rel[i + 1]) {
                int flag = 0;
                for (int k = 0; k < 2 * rel_num; k += 2) {
                    if (rel[k] == rel[i] && rel[k + 1] == rel[j + 1]) {
                        flag = 1;
                    }
                } 
                if (!flag) {
                    printf("*");
                    return 0;
                }
            }
        }
    }
    
    printf("T");
    return 0;
}

int antisymmetric(char* rel, int rel_num) {
    for (int i = 0; i < 2 * rel_num; i += 2) {
        for (int j = 0; j < 2 * rel_num; j += 2) {
            if (rel[j] == rel[i + 1] && rel[j + 1] == rel[i] && rel[i] != rel[i + 1]) {
                printf("*");
                return 0;
            }
        }
    }

    printf("A");
    return 0;
}

int main() {
    int el_num, rel_num;
    if (scanf("%d%d", &el_num, &rel_num) != 2) {
        return 1;
    }

    char* elements = malloc((size_t)(el_num) * sizeof(char));
    char* rel = malloc((size_t)(2 * rel_num) * sizeof(char));

    for (int i = 0; i < el_num; i++) {
        if (scanf(" %c", elements + (size_t)i) != 1) {
            return 1;
        }
    }

    for (int i = 0; i < rel_num; i++) {
        if (scanf(" %c %c", rel + (size_t)(2 * i), rel + (size_t)(2 * i + 1)) != 2) {
            return 1;
        }
    }

    reflexive(elements, rel, el_num, rel_num);
    symmetric(rel, rel_num);
    transitive(rel, rel_num);
    antisymmetric(rel, rel_num);
    printf("\n");

    free(elements), free(rel);

    return 0;
}