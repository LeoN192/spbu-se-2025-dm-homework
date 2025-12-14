#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void lex(char* print_el, int num) {
    for (int i = 1; i < num; i++) {
        for (int j = 0; j < num - i; j++) {
            if ((int)print_el[j] > (int)print_el[j + 1]) {
                char save = print_el[j + 1];
                print_el[j + 1] = print_el[j];
                print_el[j] = save;
            }
        }
    }
    for (int i = 0; i < num; i++) {
        if (i != num - 1) {
            printf("%c ", print_el[i]);
        } else {
            printf("%c\n", print_el[i]);
        }
    }

    free(print_el);
}

int main() {
    int el_num, edges_num;
    if (scanf("%d%d", &el_num, &edges_num) != 2) {
        return 1;
    }

    char* elements = malloc((size_t)(el_num) * sizeof(char));
    int* el_min = malloc((size_t)(el_num) * sizeof(int));
    int* el_max = malloc((size_t)(el_num) * sizeof(int));
    memset(el_min, 0, (size_t)(el_num * (int)(sizeof(int))));
    memset(el_max, 0, (size_t)(el_num * (int)(sizeof(int))));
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

    for (int i = 0; i < el_num; i++) {
        for (int j = 1; j < 2 * edges_num; j += 2) {
            if (dep[j] == elements[i]) {
                el_min[i]++;
            }
        }
    } 
    for (int i = 0; i < el_num; i++) {
        for (int j = 0; j < 2 * edges_num; j += 2) {
            if (dep[j] == elements[i]) {
                el_max[i]++;
            }
        }
    }

    int counter_min = 0;
    int counter_max = 0;

    for (int i = 0; i < el_num; i++) {
        if (el_min[i] == 0) {
            counter_min++;
        }
    }
    for (int i = 0; i < el_num; i++) {
        if (el_max[i] == 0) {
            counter_max++;
        }
    }

    char *print_el_min = malloc((size_t)counter_min * sizeof(char));
    char *print_el_max = malloc((size_t)counter_max * sizeof(char));

    int index = 0;
    for (int i = 0; i < el_num; i++) {
        if (el_min[i] == 0) {
            print_el_min[index++] = elements[i];
        }
    }
    index = 0;
    for (int i = 0; i < el_num; i++) {
        if (el_max[i] == 0) {
            print_el_max[index++] = elements[i];
        }
    }

    lex(print_el_min, counter_min);
    lex(print_el_max, counter_max);

    if (counter_min == 1) {
        for (int i = 0; i < el_num; i++) {
            if (el_min[i] == 0) {
                printf("%c\n", elements[i]);
                break;
            }
        }
    } else {
        printf("-\n");
    }
    if (counter_max == 1) {
        for (int i = 0; i < el_num; i++) {
            if (el_max[i] == 0) {
                printf("%c\n", elements[i]);
                break;
            }
        }
    } else {
        printf("-\n");
    }

    free(elements), free(el_min), free(el_max), free(dep);

    return 0;
}