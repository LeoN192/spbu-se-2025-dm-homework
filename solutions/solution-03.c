#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int el_num, edges_num;
    if (scanf("%d%d", &el_num, &edges_num) != 2) {
        return 1;
    }

    char* elements = malloc((size_t)(el_num) * sizeof(char));
    int* el_dep_num = malloc((size_t)(el_num) * sizeof(int));
    memset(el_dep_num, 0, (size_t)(el_num * (int)(sizeof(int))));
    char* dep = malloc((size_t)(2 * edges_num) * sizeof(char));

    for (int i = 0; i < el_num; i++) {
        if (scanf(" %c", elements + (size_t)i) != 1) {
            return 1;
        }
    }

    for (int i = 0; i < edges_num; i++) {
        if (scanf(" %c %c", dep + (size_t)(2 * i), dep + (size_t)(2 * i + 1)) != 2) {
            return 1;
        }
    }

    for (int k = 1; k < el_num + 1; k++) {
        for (int i = 0; i < el_num; i++) {
            if (elements[i] != '\0') {
                for (int j = 1; j < 2 * edges_num; j += 2) {
                    if (dep[j] == elements[i] && dep[j - 1] != '\0') {
                        el_dep_num[i]++;
                    }
                }
            }
        }
        for (int i = 0; i < el_num; i++) {
            if (el_dep_num[i] == 0 && elements[i] != '\0') {
                printf("%c %d\n", elements[i], k);
                memset(el_dep_num, 0, (size_t)(el_num * (int)(sizeof(int))));
                for (int j = 0; j < 2 * edges_num; j += 2) {
                    if (dep[j] == elements[i]) {
                        dep[j] = '\0';
                    }
                }
                elements[i] = '\0';
                break;
            }
        }
    }
    
    free(elements), free(el_dep_num), free(dep);

    return 0;
}