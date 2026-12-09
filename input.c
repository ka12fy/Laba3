#include "input.h"
#include "rows.h"
#include "finish_codes.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <inttypes.h>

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
            if (*len_res > 1) {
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
                printf("Пара чисел вида \"<номер элемента> <новое значение>\":\n");
                break;
            case NUMBER_OUT_OF_RANGE:
                printf("Значение числа должно быть в границах [%lld; %lld]\n", LLONG_MIN, LLONG_MAX);
                printf("Пара чисел вида \"<номер элемента> <новое значение>\":\n");
                break;
            case INVALID_NUMBER_PAIR:
                printf("Введите 2 числа вида \"<номер элемента> <новое значение>\":\n");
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
        while (*begin == ' ' || *begin == '\t') {
            begin++;
        }
        if (*begin == '-') {
            *finish_code = ITEM_NUMBER_ERROR;
            continue;
        }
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
        while (*end == ' ' || *end == '\t') {
            end++;
        }
        if (*end == '\n') {
            end++;
        }
        if (*end != '\0') {
            *finish_code = INVALID_NUMBER_PAIR;
            continue;
        }
        
        if (item_number > size_of_stack || item_number < 1) {
            *finish_code = ITEM_NUMBER_ERROR;
            continue;
        }
        res_is_ok = 1;
    }
    edit_number(top, (size_t)item_number, new_num, finish_code);
    printf("Элемент успешно изменён. Текущий список:\n");
    print_stack(*top, finish_code);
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
    srand(42);
    simple_generate_test_file("test_file.txt", 20, finish_code);
    simple_generate_test_file("test_file.txt", 100, finish_code);
    simple_generate_test_file("test_file.txt", 1000, finish_code);
    simple_generate_test_file("test_file.txt", 5000, finish_code);
    simple_generate_test_file("test_file.txt", 20000, finish_code);
    simple_generate_test_file("test_file.txt", 60000, finish_code);
}


void generate_test_file(char filename[], long long numbers_amount, int seed, int up_lim, int down_lim, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    long long width = (long long)up_lim - down_lim + 1;
    if (width > (long long)RAND_MAX + 1 || width <= 0) {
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


void print_2_rows_from_file(char filename[], char buf[], int size, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    FILE *f_open = fopen(filename, "r");
    if (f_open == NULL) {
        *finish_code = FILE_OPEN_ERROR;
        return;
    }
    char *previous = NULL, *last = NULL;

    while (*finish_code == FINISH_OK) {
        char *result = malloc(sizeof *result);
        if (result == NULL) {
            *finish_code = MALLOC_ERROR;
            break;
        }
        *result = '\0';
        size_t len_res = 1;

        read_line(buf, size, &result, &len_res, f_open, finish_code);
        if (*finish_code == ENTER_EOF) {
            free(result);
            *finish_code = FINISH_OK;
            break;
        } else if (*finish_code == FINISH_OK) {
            free(previous);
            previous = last;
            last = result;
        } else {
            free(result);
            break;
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

