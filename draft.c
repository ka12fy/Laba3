#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>
#include <inttypes.h>
#include <errno.h>
#include <time.h>
#include "draft.h"


struct Number{
    long long a;
    struct Number *next;
};


void read_short_line(char buf[], int size, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    if (fgets(buf, size, stdin) == NULL){
        *finish_code = ENTER_EOF;
        return;
    }
    int len = (int)strlen(buf);
    if (len > 0 && buf[len-1] == '\n'){
        return;
    }

    int extra = 0;
    scanf("%*[ \t]");
    scanf("%*1[^\n]%n", &extra);
    scanf("%*[^\n]");
    scanf("%*1[\n]");

    if (extra) {
        *finish_code = INPUT_TOO_LONG;
    }
}


void peak_action_1or2(char buf[], int *action, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    int res_is_ok = 0;
    while (res_is_ok == 0) {
        read_short_line(buf, BUF_MAX, finish_code);
        if (*finish_code == INPUT_TOO_LONG) {
            printf("Введённая строка превышает допустимую длину.\n");
            printf("Пожалуйста, введите 1 или 2:\n");
            *finish_code = FINISH_OK;
            continue;
        }
        if (*finish_code != FINISH_OK) {
            return;
        }
        char option;
        int pos = 0;
        int number_of_symbols = sscanf(buf, " %c %n", &option, &pos);
        if (number_of_symbols == 1 && buf[pos] == '\0' && 
            (option == '1' || option == '2')) {
                *action = option - '0';
                res_is_ok = 1;
        } else {
            printf("Пожалуйста, введите '1' или '2':\n");
        }
    }
}


void enter_y_or_Y(char buf[], char *desire, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    int answer_is_correct = 0;
    while (answer_is_correct == 0){
        read_short_line(buf, BUF_MAX, finish_code);
        if (*finish_code == INPUT_TOO_LONG) {
            printf("Строка слишком длинная. Введите 'y' или 'n':\n");
            *finish_code = FINISH_OK;
            continue;
        }
        if (*finish_code != FINISH_OK) {
            return;
        }
        int pos = 0;
        int number_of_symbols = sscanf(buf, " %c %n", desire, &pos);
        if (number_of_symbols == 1 && buf[pos] == '\0' && 
            (*desire == 'Y' || *desire == 'y' || *desire == 'N' || *desire == 'n')){
                answer_is_correct = 1;
        } else {
            printf("Пожалуйста, введите 'y' или 'n':\n");
        }
    }
}


// строка в result
// насчет проверки (len > 0) - проблемы, если в stdin поставить файл, в котором стоит '\0'
void read_line(char buf[], int size, char **result, size_t *len_res, FILE *stream, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    while (1) {
        if (fgets(buf, size, stream) == NULL) {
            if (ferror(stream)) {
                *finish_code = READ_ERROR;
                return;
            }
            *finish_code = ENTER_EOF;
            return;
        }

        size_t len = strlen(buf);
        if (buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
            if (*len_res > SIZE_MAX - len + 1) {
                *finish_code = LINE_SIZE_OVERFLOW;
                return;
            }

            char *q = realloc(*result, *len_res + len - 1);
            if (q == NULL) {
                *finish_code = REALLOC_ERROR;
                return;
            }
            *result = q;
            *len_res += len - 1;

            strcat(*result, buf);
            return;
        } else {
            if (*len_res > SIZE_MAX - len) {
                *finish_code = LINE_SIZE_OVERFLOW;
                return;
            }

            char *q = realloc(*result, *len_res + len);
            if (q == NULL) {
                *finish_code = REALLOC_ERROR;
                return;
            }
            *result = q;
            *len_res += len;

            strcat(*result, buf);
        }
    }
}


// // ряд записан в стек по адресу *top
// void enter_row_of_numbers(char buf[], char **result, size_t *len_res, FILE *stream, int *finish_code){
//     if (*finish_code != FINISH_OK) {
//         return;
//     }
//     read_line(buf, BUF_MAX, result, len_res, stream, finish_code);
// }


void push(long long new_num, struct Number **top, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    struct Number *new_number = malloc(sizeof *new_number);
    if (new_number == NULL) {
        *finish_code = MALLOC_ERROR;
        return;
    }
    new_number->a = new_num;
    new_number->next = *top;
    *top = new_number;
}


int pop(long long *pulled_num, struct Number **top, int *finish_code){
    if (*finish_code != FINISH_OK || *top == NULL) {
        return 0;
    }
    struct Number *free_top = *top;
    *pulled_num = (*top)->a;
    *top = (*top)->next;

    free(free_top);
    return 1;
}


void enter_new_element(char buf[], struct Number **top, size_t size_of_stack, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    int res_is_ok = 0;
    uintmax_t item_number;
    long long new_num;
    while (res_is_ok == 0) {
        switch (*finish_code) {
            case ITEM_NUMBER_ERROR:
                printf("Введите корректный номер элемента (не более %zu)\n", size_of_stack);
                break;
            case NUMBER_OUT_OF_RANGE:
                printf("Значение числа должно быть в границах [%lld; %lld]\n", LLONG_MIN, LLONG_MAX);
                break;
            case INVALID_NUMBER_PAIR:
                printf("Введите 2 числа вида \"<номер элемента> <новое значение>\"\n");
                break;
        }
        *finish_code = FINISH_OK;

        read_short_line(buf, BUF_MAX, finish_code);
        if (*finish_code == INPUT_TOO_LONG) {
            printf("Введённая строка превышает допустимую длину.\n");
            printf("Введите пару чисел вида \"<номер элемента> <новое значение>\"\n");
            *finish_code = FINISH_OK;
            continue;
        }
        if (*finish_code != FINISH_OK) {
            return;
        }

        errno = 0;
        char *begin = buf;
        char *end;
        item_number = strtoumax(begin, &end, 10);
        if (errno == ERANGE) {
            *finish_code = ITEM_NUMBER_ERROR;
            continue;
        }
        if (begin == end) {
            *finish_code = ITEM_NUMBER_ERROR;
            continue;
        }
        if (*end != ' ') {
            *finish_code = ITEM_NUMBER_ERROR;
            continue;
        }
        begin = end;
        new_num = strtoll(begin, &end, 10);
        if (errno == ERANGE) {
            *finish_code = NUMBER_OUT_OF_RANGE;
            continue;
        }
        if (begin == end) {
            *finish_code = NUMBER_OUT_OF_RANGE;
            continue;
        }
        int extra = 0;
        sscanf(end, "%*[ \t]");
        sscanf(end, "%*1[^\n]%n", &extra);
        sscanf(end, "%*[^\n]");
        sscanf(end, "%*1[\n]");
        if (extra == 1) {
            *finish_code = INVALID_NUMBER_PAIR;
            continue;
        }

        if (item_number > size_of_stack) {
            *finish_code = ITEM_NUMBER_ERROR;
            continue;
        }
        res_is_ok = 1;
    }
    edit_number(*top, item_number, new_num, finish_code);
}


// ряд записан в стек, адрес - *top, размер - в n
void read_buf(char *result, struct Number **top, size_t *n, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    struct Number *temp_top = NULL;
    char *begin = result;
    char *end;
    size_t amount_of_elements = 0;

    while (*finish_code == FINISH_OK) {
        errno = 0;
        long long num = strtoll(begin, &end, 10);
        if (errno == ERANGE) {
            *finish_code = NUMBER_OUT_OF_RANGE;
            break;
        }

        if (begin == end) {
            while (*begin == ' ' || *begin == '\t') {
                begin++;
            }
            if (*begin != '\0') {
                *finish_code = INVALID_NUMBER;
            }
            break;
        }

        if (*end == ' ' || *end == '\t' || *end == '\0') {
            push(num, &temp_top, finish_code);
            if (*finish_code != FINISH_OK) {
                break;
            }
            if (amount_of_elements != SIZE_MAX) {
                amount_of_elements += 1;
            } else {
                *finish_code = STACK_SIZE_OVERFLOW;
            }
            begin = end;
        } else {
            *finish_code = INVALID_NUMBER;
        }
    }

    if (*finish_code == FINISH_OK) {
        long long new_num;
        while (pop(&new_num, &temp_top, finish_code) != 0) {
            push(new_num, top, finish_code);
            if (*finish_code != FINISH_OK) {
                free_stack(top);
                break;
            }
        }
    }

    if (*finish_code != FINISH_OK) {
        free_stack(&temp_top);
        amount_of_elements = 0;
    } else if (amount_of_elements == 0) {
        *finish_code = EMPTY_ROW;
    }
    *n = amount_of_elements;
}


// Выводит стек от вершины, добавляюю пробелы и '\n'
void print_stack(const struct Number *top, int *finish_code) {
    if (*finish_code != FINISH_OK) {
        return;
    }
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


// Передавать уже проверенный номер
void edit_number(struct Number *top, long long item_number, long long new_num, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    struct Number *current_top = top;
    struct Number *temp_top = NULL;
    long long curr_num;
    for (size_t i = 0; i < (item_number - 1); i++){
        pop(&curr_num, &current_top, finish_code);
        push(curr_num, &temp_top, finish_code);
        if (*finish_code != FINISH_OK) {
            return;
        }
    }
    pop(&curr_num, &current_top, finish_code);
    push(new_num, &temp_top, finish_code);
    if (*finish_code != FINISH_OK) {
        return;
    }
    for (size_t i = 0; i < item_number; i++){
        pop(&curr_num, &temp_top, finish_code);
        push(curr_num, &top, finish_code);
        if (*finish_code != FINISH_OK) {
            return;
        }
    }
}


void write_stack_in_file(char filename[], struct Number *top, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    FILE *f_open = fopen(filename, "a");
    if (f_open == NULL) {
        *finish_code = FILE_OPEN_ERROR;
        return;
    }
    struct Number *current_top = top;

    while (current_top != NULL) {
        if (fprintf(f_open, "%lld", current_top->a) < 0) {
            *finish_code = FILE_WRITE_ERROR;
            break;
        }
        if ((current_top = current_top->next) != NULL) {
            if (fprintf(f_open, " ") < 0) {
                *finish_code = FILE_WRITE_ERROR;
                break;
            }
        } else {
            if (fprintf(f_open, "\n") < 0) {
                *finish_code = FILE_WRITE_ERROR;
                break;
            }   
        }
    }

    if (fclose(f_open) == EOF && *finish_code == FINISH_OK) {
        *finish_code = FILE_CLOSE_ERROR;
    }
}


void simple_generate_test_file(char filename[], long long numbers_amount, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    FILE *f_open = fopen(filename, "a");
    if (f_open == NULL) {
        *finish_code = FILE_OPEN_ERROR;
        return;
    }
    srand(42);
    int curr_num;
    for (long long i = 0; i < numbers_amount; i++){
        curr_num = rand();
        if (fprintf(f_open, "%d", curr_num) < 0) {
            *finish_code = FILE_WRITE_ERROR;
            break;
        }
        if (i != numbers_amount - 1) {
            if (fprintf(f_open, " ") < 0) {
                *finish_code = FILE_WRITE_ERROR;
                break;
            }
        } else if (fprintf(f_open, "\n") < 0) {
            *finish_code = FILE_WRITE_ERROR;
        }
    }
    if (fclose(f_open) == EOF && *finish_code == FINISH_OK) {
        *finish_code = FILE_CLOSE_ERROR;
    }
}


void generate_6_rows_file(int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    FILE *clean = fopen("test_file.txt", "w");
    if (clean == NULL) {
        *finish_code = FILE_OPEN_ERROR;
        return;
    }
    if (fclose(clean) == EOF && *finish_code == FINISH_OK) {
        *finish_code = FILE_CLOSE_ERROR;
    }
    simple_generate_test_file("test_file.txt", 20, finish_code);
    simple_generate_test_file("test_file.txt", 100, finish_code);
    simple_generate_test_file("test_file.txt", 1000, finish_code);
    simple_generate_test_file("test_file.txt", 5000, finish_code);
    simple_generate_test_file("test_file.txt", 20000, finish_code);
    simple_generate_test_file("test_file.txt", 60000, finish_code);
}


// Проверка перед передачей в функцию в main:
// if (down_lim < INT_MIN || up_lim > INT_MAX || down_lim > up_lim) {
//     fprintf(stderr, "Некорректные границы генерации\n");
//     return EXIT_FAILURE;
// }
void generate_test_file(char filename[], long long numbers_amount, int seed, int up_lim, int down_lim, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    long long width = (long long)up_lim - down_lim + 1;
    if (width > (long long)RAND_MAX + 1) {
        *finish_code = GENERATION_RANGE_ERROR;
        return;
    }
    FILE *f_open = fopen(filename, "w");
    if (f_open == NULL) {
        *finish_code = FILE_OPEN_ERROR;
        return;
    }
    srand(seed);
    int curr_num;
    for (long long i = 0; i < numbers_amount; i++){
        curr_num = (int)((long long)rand() % width + down_lim);
        if (fprintf(f_open, "%d", curr_num) < 0) {
            *finish_code = FILE_WRITE_ERROR;
            break;
        }
        if (i != numbers_amount - 1) {
            if (fprintf(f_open, " ") < 0) {
                *finish_code = FILE_WRITE_ERROR;
                break;
            }
        } else if (fprintf(f_open, "\n") < 0) {
            *finish_code = FILE_WRITE_ERROR;
        }
    }
    if (fclose(f_open) == EOF && *finish_code == FINISH_OK) {
        *finish_code = FILE_CLOSE_ERROR;
    }
}


void insert_sort_stack(struct Number **new_top, struct Number **old_top, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    long long curr_num;
    
    struct Number **prev_next;
    int res_of_pop = pop(&curr_num, old_top, finish_code);
    if (res_of_pop != 0) {
        push(curr_num, new_top, finish_code);      // Создали первый узел нового списка, new_top - его адрес
        if (*finish_code != FINISH_OK) {
            free_stack(old_top);
            return;
        } 
    }
    res_of_pop = pop(&curr_num, old_top, finish_code);

    while (res_of_pop != 0) {
        
        prev_next = new_top;
        while (curr_num > (*prev_next)->a) {

            prev_next = &((*prev_next)->next);
            if (*prev_next == NULL){
                break;
            }
        }

        push(curr_num, prev_next, finish_code);
        if (*finish_code != FINISH_OK) {
            free_stack(new_top);
            free_stack(old_top);
            return;
        }

        res_of_pop = pop(&curr_num, old_top, finish_code);
    }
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


// слияние 2х отсортированных списков, sorted_top - его вершина
void merge_2_stack(struct Number **top_1, struct Number **top_2, struct Number **sorted_top, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    long long curr_num;
    struct Number *new_top = NULL;

    while (*top_1 != NULL || *top_2 != NULL) {
        struct Number **source = top_1;
        if (*top_1 == NULL || (*top_2 != NULL && (*top_2)->a < (*top_1)->a)){
            source = top_2;
        }
        pop(&curr_num, source, finish_code);

        push(curr_num, &new_top, finish_code);
        if (*finish_code != FINISH_OK) {
            free_stack(top_1);
            free_stack(top_2);
            free_stack(&new_top);
            return;
        }
    }

    long long new_num;
    while (pop(&new_num, &new_top, finish_code) != 0) {
        push(new_num, sorted_top, finish_code);
        if (*finish_code != FINISH_OK) {
            free_stack(&new_top);
            free_stack(sorted_top);
            return;
        }
    }
}


// Разделение списка на 2 равных (d<=1), новые вершины - в top и second_top, в n1 и n2 - их адреса
void devide_stack(struct Number **top, struct Number **second_top, size_t n, size_t *n_1, size_t *n_2, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    long long new_num;
    *n_2 = n / 2;
    *n_1 = n - *n_2;
    for (size_t i = 0; i < *n_2; i++){
        pop(&new_num, top, finish_code);
        push(new_num, second_top, finish_code);
        if (*finish_code != FINISH_OK) {
            free_stack(top);
            free_stack(second_top);
            return;
        }
    }
}


// Сортировка слиянием, новая вершина - sorted_top, top - очищен
void merge_sort_stack(struct Number **top, struct Number **sorted_top, const size_t n, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    size_t curr_n = n, n_1, n_2;
    struct Number *sec_top = NULL;

    if (n == 1) {
        *sorted_top = *top;
        *top = NULL;
        return;
    }

    devide_stack(top, &sec_top, curr_n, &n_1, &n_2, finish_code);
    if (*finish_code != FINISH_OK) {
        return;
    }
    struct Number *sort_1 = NULL, *sort_2 = NULL;

    merge_sort_stack(top, &sort_1, n_1, finish_code);
    if (*finish_code != FINISH_OK) {
        free_stack(&sec_top);
        return;
    }
    merge_sort_stack(&sec_top, &sort_2, n_2, finish_code);
    if (*finish_code != FINISH_OK) {
        free_stack(&sort_1);
        return;
    }

    merge_2_stack(&sort_1, &sort_2, sorted_top, finish_code);
}


void copy_stack(struct Number **top, struct Number **new_top, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    struct Number *current_top = *top;
    struct Number *temp_top = NULL;
    while (current_top != NULL) {
        push(current_top->a, &temp_top, finish_code);
        if (*finish_code != FINISH_OK) {
            free_stack(&temp_top);
            return;
        }
        current_top = current_top->next;
    }
    long long new_num;
    while (pop(&new_num, &temp_top, finish_code) != 0) {
        push(new_num, new_top, finish_code);
        if (*finish_code != FINISH_OK) {
            free_stack(new_top);
            free_stack(&temp_top);
            return;
        }
    }
}


void print_2_rows_from_file(char filename[], char buf[], int size, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    FILE *f_open = fopen(filename, "r");
    if (f_open == NULL) {
        *finish_code = FILE_OPEN_ERROR;
        return;
    }
    int end_of_file = 0;

    char *previous = NULL, *last = NULL;
    while (*finish_code == FINISH_OK && end_of_file == 0) {
        char *result = malloc(sizeof *result);
        if (result == NULL) {
            *finish_code = MALLOC_ERROR;
            break;
        }
        *result = '\0';
        size_t len_res = 1;

        while (1) {
            if (fgets(buf, size, f_open) == NULL) {
                if (ferror(f_open)) {
                    *finish_code = READ_ERROR;
                } else {
                    end_of_file = 1;
                }
                break;
            }

            size_t len = strlen(buf);
            if (buf[len - 1] == '\n') {
                buf[len - 1] = '\0';
                if (len_res > SIZE_MAX - len + 1) {
                    *finish_code = LINE_SIZE_OVERFLOW;
                    break;
                }

                char *q = realloc(result, len_res + len - 1);
                if (q == NULL) {
                    *finish_code = REALLOC_ERROR;
                    break;
                }
                result = q;
                len_res += len - 1;

                strcat(result, buf);
                break;
            } else {
                if (len_res > SIZE_MAX - len) {
                    *finish_code = LINE_SIZE_OVERFLOW;
                    break;
                }

                char *q = realloc(result, len_res + len);
                if (q == NULL) {
                    *finish_code = REALLOC_ERROR;
                    break;
                }
                result = q;
                len_res += len;

                strcat(result, buf);
            }
        }
        if (*finish_code == FINISH_OK && !end_of_file) {
            free(previous);
            previous = last;
            last = result;
        } else {
            free(result);
        }
    }

    if (fclose(f_open) == EOF && *finish_code == FINISH_OK) {
        *finish_code = FILE_CLOSE_ERROR;
    }
    if (*finish_code == FINISH_OK) {
        if (previous != NULL && last != NULL) {
            printf("Предыдущий введённый ряд:\n%s\n", previous);
            printf("Отсортированный ряд:\n%s\n", last);
        } else {
            *finish_code = NOT_ENOUGH_ROWS;
        }
    }
    free(previous);
    free(last);
}

