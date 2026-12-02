#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>


struct Number{
    long long a;
    struct Number *next;
};


// 1 - записано в result, 0 - ошибка readlloc'a, -1 - EOF (все что до этого - в result);
// -2 - лимит размера result'а, -3 - ошибка чтения из stdin (пока тестово)
// насчет проверки (len > 0) - проблемы, если в stdin поставить файл, в котором стоит '\0'
int read_line(char buf[], int size, char **result, size_t *len_res){
    while (1) {
        if (fgets(buf, size, stdin) == NULL) {
            if (ferror(stdin)) {
                return -3;
            }
            return -1;
        }

        size_t len = strlen(buf);
        if (buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
            if (*len_res > SIZE_MAX - len + 1) {
                return -2;
            }

            char *q = realloc(*result, *len_res + len - 1);
            if (q == NULL) {
                return 0;
            }
            *result = q;
            *len_res += len - 1;

            strcat(*result, buf);
            return 1;
        } else {
            if (*len_res > SIZE_MAX - len) {
                return -2;
            }

            char *q = realloc(*result, *len_res + len);
            if (q == NULL) {
                return 0;
            }
            *result = q;
            *len_res += len;

            strcat(*result, buf);
        }
    }
}


// 1 = число записано в новую структуру, *top указывает на ее адрес; 0 = ошибка malloc'а
int push(long long new_num, struct Number **top){
    struct Number *new_number = malloc(sizeof *new_number);
    if (new_number == NULL) {
        return 0;
    }
    new_number->a = new_num;
    new_number->next = *top;
    *top = new_number;
    return 1;
}


// 0 = top указывает на NULL (стек уже пуст); 1 = достали номер, в *top - адрес новой вершины
int pop(long long *pulled_num, struct Number **top){
    if (*top == NULL) {
        return 0;
    }
    struct Number *free_top = *top;
    *pulled_num = (*top)->a;
    *top = (*top)->next;

    free(free_top);
    return 1;
}


// 0 = все перенесено в список, в n - кол-во элементов; -3/-2 = переполнение size_t/llong; -1 = ошибка malloc'а; 1 = не всё в result - числа
int read_buf(char *result, struct Number **top, size_t *n){
    char *begin = result;
    char *end;
    int mistake = 0;
    size_t amount_of_elements = 0;

    // mistake: -2 = переполнение llong; -1 = ошибка malloc'а; 0 = все ок; 1 = некорректное число в строке
    while (mistake == 0) {
        errno = 0;
        long long num = strtoll(begin, &end, 10);
        if (errno == ERANGE) {
            mistake = -2;
            break;
        }

        if (begin == end) {
            while (*begin == ' ' || *begin == '\t') {
                begin++;
            }
            if (*begin != '\0') {
                mistake = 1;
            }
            break;
        }

        if (*end == ' ' || *end == '\t' || *end == '\0') {
            if (push(num, top) == 0) {
                mistake = -1;
                break;
            }
            if (amount_of_elements != SIZE_MAX) {
                amount_of_elements += 1;
            } else {
                mistake = -3;
            }
            begin = end;
        } else {
            mistake = 1;
        }
    }

    if (mistake != 0) {
        free_stack(top);
        amount_of_elements = 0;
    }
    *n = amount_of_elements;
    return mistake;
}


// Выводит стек от вершины, добавляюю пробелы и '\n'
void print_stack(const struct Number *top) {
    const struct Number *current_next = top;
    printf("Текущий список (от вершины):\n");
    while (current_next != NULL) {
        printf("%lld", current_next->a);
        current_next = current_next->next;
        if (current_next != NULL) {
            printf(" ");
        }
    }
    printf("\n");
}


// 1 - result записан в файл, 0 - ошибка отрытия файла, -1 - ошибка закрытия файла, -2 - ошибка записи в символа в файл
int write_stack_in_file(char filename[], char *result, size_t len_res){
    FILE *f_open = fopen(filename, "a");
    if (f_open == NULL) {
        return 0;
    }
    int correct = 1;

    int need_space = 0, space = 1;
    for (size_t i = 0; i < len_res; i++){
        if (*(result + i) == ' ' || *(result + i) == '\t') {
            if (space == 0) {
                need_space = 1;
            }
        } else if (*(result + i) == '\0') {
            if (fputc('\n', f_open) == EOF) {
                correct = -2;
                break;
            }
        } else {
            if (need_space == 1) {
                if (fputc(' ', f_open) == EOF) {
                    correct = -2;
                    break;
                }
            }
            if (fputc(*(result + i), f_open) == EOF) {
                correct = -2;
                break;
            }
            need_space = 0;
            space = 0;
        }
    }

    if (fclose(f_open) == EOF && correct == 1) {
        correct = -1;
    }
    return correct;
}


// 0 - ошибка malloc'а, 1 - новый отсортированный список, в new_top - его вершина
int insert_sort_stack(struct Number **new_top, struct Number **old_top){
    long long curr_num;
    
    struct Number **prev_next;
    int res_of_pop = pop(&curr_num, old_top);
    if (res_of_pop != 0) {
        if (push(curr_num, new_top) == 0) {      // Создали первый узел нового списка, new_top - его адрес
            free_stack(old_top);
            return 0;
        } 
    }
    res_of_pop = pop(&curr_num, old_top);

    while (res_of_pop != 0) {
        
        prev_next = new_top;
        while (curr_num > (*prev_next)->a) {

            prev_next = &((*prev_next)->next);
            if (*prev_next == NULL){
                break;
            }
        }

        if (push(curr_num, prev_next) == 0) {
            free_stack(new_top);
            free_stack(old_top);
            return 0;
        }

        res_of_pop = pop(&curr_num, old_top);
    }
    return 1;
}


// Освобождает все узлы списка и значение *top
void free_stack(struct Number **top){
    struct Number *free_node, *current_top = *top;
    while (current_top != NULL) {
        free_node = current_top;
        current_top = free_node->next;
        free(free_node);
    }
    *top = NULL;
}


// 1- все в sorted_top, 0 - ошибка malloc'а при push() в new_top, -1 - ошибка malloc'а при push() в sorted_top
int merge_2_stack(struct Number **top_1, struct Number **top_2, struct Number **new_top, struct Number **sorted_top){
    long long curr_num;

    while (*top_1 != NULL || *top_2 != NULL) {
        struct Number **source = top_1;
        if (*top_1 == NULL || (*top_2 != NULL && (*top_2)->a < (*top_1)->a)){
            source = top_2;
        }
        pop(&curr_num, source);

        if (push(curr_num, new_top) == 0) {
            free_stack(top_1);
            free_stack(top_2);
            free_stack(new_top);
            return 0;
        }
    }

    long long new_num;
    while (pop(&new_num, new_top) != 0) {
        if (push(new_num, sorted_top) == 0) {
            free_stack(new_top);
            free_stack(sorted_top);
            return -1;
        }
    }
    return 1;
}


// 1 - *top и *second_top указывают на 2 новых половины, 0 - ошибка malloc'a в push()
int devide_stack(struct Number **top, struct Number **second_top, size_t n){
    long long new_num;
    for (size_t i = 0; i < n; i++){
        pop(&new_num, top);
        if (push(new_num, second_top) == 0) {
            free_stack(top);
            free_stack(second_top);
            return 0;
        }
    }
    return 1;
}


// 
int merge_sort_stack(struct Number **top, struct Number **sorted_top, const size_t n){
    size_t *curr_n = n;
    while (*curr_n > 1) {
        struct Number **sec_top;
        if (devide_stack(top, sec_top, curr_n) == 0) {
            return 0;
        }
        size_t n_1 = *curr_n / 2, n_2 = *curr_n - (*curr_n / 2);
    }
    
}


