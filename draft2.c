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


// -1 = EOF, 0 = не вошлось в size, 1 = успешный ввод
int read_short_line(char buf[], int size){
    if (fgets(buf, size, stdin) == NULL){
        return -1;
    }
    int len = (int)strlen(buf);
    if (len > 0 && buf[len-1] == '\n'){
        return 1;
    }

    int extra = 0;
    scanf("%*[ \t]");
    scanf("%*1[^\n]%n", &extra);
    scanf("%*[^\n]");
    scanf("%*1[\n]");

    return extra ? 0:1;
}


// 0 - EOF, 1 - выбор в action
int peak_action_1or2(char buf[], int *action){
    int local_res_of_func, res_is_ok = 0;
    while (res_is_ok == 0) {
        if ((local_res_of_func = read_short_line(buf, BUF_MAX)) != 1) {
            if (local_res_of_func == -1) {
                printf("Введён EOF, программа завершает работу.\n");
                return 0;
            } else if (local_res_of_func == 0) {
                printf("Введённая строка превышает допустимую длину.\n");
                printf("Пожалуйста, введите пару чисел вида \"<номер элемента> <новое значение>\"\n");
                continue;
            }
        }
    }
    return 1;
}


// 1 - записано в result, 0 - ошибка realloc'a, -1 - EOF (все что до этого - в result);
// -2 - лимит размера result'а, -3 - ошибка чтения из stdin (пока тестово)
// насчет проверки (len > 0) - проблемы, если в stdin поставить файл, в котором стоит '\0'
int read_line(char buf[], int size, char **result, size_t *len_res, FILE *stream){
    while (1) {
        if (fgets(buf, size, stream) == NULL) {
            if (ferror(stream)) {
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


// 1 - ряд в result, 2 - слишком длинная строка, 0 - ошибка (не пользователя)
int enter_row_of_numbers(char buf[], char **result, size_t *len_res, FILE *stream){
    int local_res_of_func = read_line(buf, BUF_MAX, result, len_res, stream);
    if (local_res_of_func != 1) {
        switch (local_res_of_func){
            case 0:
                printf("Ошибка выделения памяти (через realloc).\n");
                break;
            case -1:
                printf("Введён EOF Программа завершает работу.\n");
                break;
            case -2:
                printf("Превышен лимит допустимой длины строки (size_t).\n");
                return 2;
                break;
            case -3:
                printf("Ошибка чтения введенной строки (stdin).\n");
                break;
            }
        return 0;
    }
    return 1;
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


// 1 - y/n в desire, 0 - EOF
int enter_y_or_Y(char buf[], char *desire){
    printf("\nХотите изменить еще одно значние? (y/n)\n");
    int answer_is_correct = 0;
    while (answer_is_correct == 0){
        int correct_input = read_short_line(buf, BUF_MAX);
        if (correct_input == -1){
            printf("Введен EOF. Программа завершила работу.\n");
            return 0;
        }
        if (correct_input == 0){
            printf("Строка слишком длинная.\n");
            continue;
        }
        int pos = 0;
        int number_of_symbols = sscanf(buf, " %c %n", desire, &pos);
        if (number_of_symbols == 1 && buf[pos] == '\0' && 
            (desire == 'Y' || desire == 'y' || desire == 'N' || desire == 'n')){
                answer_is_correct = 1;
        } else{
            printf("Пожалуйста, введите 'y' или 'n':\n");
        }
    }
    return 1;
}


// 1 - число заменено, 0 - введён EOF
int enter_new_element(char buf[], struct Number **top, size_t size_of_stack){
    int local_res_of_func, mistake = 0, res_is_ok = 0;
    uintmax_t item_number;
    long long new_num;
    while (res_is_ok == 0) {
        switch (mistake) {
            case -1:
                printf("Введите корректный номер элемента (не более %zu)\n", size_of_stack);
                break;
            case -2:
                printf("Значение числа должно быть в границах [%lld; %lld]\n", LLONG_MIN, LLONG_MAX);
                break;
            case -3:
                printf("Введите 2 числа вида \"<номер элемента> <новое значение>\"\n");
                break;
            case -4:
                printf("Введите корректный номер элемента (не более %zu)\n", size_of_stack);
                break;
        }

        if (local_res_of_func = read_short_line(buf, BUF_MAX) != 1) {
            if (local_res_of_func == -1) {
                printf("Введён EOF, программа завершает работу.\n");
                return 0;
            } else if (local_res_of_func == 0) {
                printf("Введённая строка превышает допустимую длину.\n");
                printf("Введите пару чисел вида \"<номер элемента> <новое значение>\"\n");
                continue;
            }
        }

        errno = 0;
        long long new_num;
        char begin = buf;
        char *end;
        item_number = strtoumax(begin, &end, 10);
        if (errno == ERANGE) {
            mistake = -1;
            continue;
        }
        if (begin == end) {
            mistake = -1;
            continue;
        }
        if (*end != ' ') {
            mistake = -1;
            continue;
        }
        begin = end;
        new_num = strtoll(begin, &end, 10);
        if (errno == ERANGE) {
            mistake = -2;
            continue;
        }
        if (begin == end) {
            mistake = -2;
            continue;
        }
        int extra = 0;
        sscanf(end, "%*[ \t]");
        sscanf(end, "%*1[^\n]%n", &extra);
        sscanf(end, "%*[^\n]");
        sscanf(end, "%*1[\n]");
        if (extra == 1) {
            mistake = -3;
            continue;
        }

        if (item_number > size_of_stack) {
            mistake = -4;
            continue;
        }
        res_is_ok = 1;
    }
    edit_number(*top, item_number, new_num);
    return 1;
}


// 0 = все в списке, n - кол-во эл-ов; -3/-2 = переполнение size_t/llong; -1 = ошибка malloc'а; 1 = не числа; 2 = пустая строка
int read_buf(char *result, struct Number **top, size_t *n){
    struct Number *temp_top = NULL;
    char *begin = result;
    char *end;
    int mistake = 0;
    size_t amount_of_elements = 0;

    // mistake: -2 = переполнение llong; -1 = ошибка malloc'а; 0 = все ок; 1 = некорректное число в строке; 2 = пустая строка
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
            if (push(num, &temp_top) == 0) {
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

    if (mistake == 0) {
        long long new_num;
        while (pop(&new_num, &temp_top) != 0) {
            if (push(new_num, top) == 0) {
                free_stack(top);
                mistake = -1;
                break;
            }
        }
    }

    if (mistake != 0) {
        free_stack(&temp_top);
        amount_of_elements = 0;
    } else if (amount_of_elements == 0) {
        mistake = 2;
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


// Передавать уже проверенный номер
void edit_number(struct Number *top, long long item_number, long long new_num){
    struct Number *current_top = top;
    for (size_t i = 0; i < (item_number - 1); i++){
        current_top = current_top->next;
    }
    current_top->a = new_num;
}


// 1 - result записан в файл, 0 - ошибка отрытия файла, -1 - ошибка закрытия файла, -2 - ошибка записи в символа в файл
int write_result_in_file(char filename[], char *result, size_t len_res){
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


// 1 - числа записаны в файл, 0 - ошибка отрытия файла, -1 - ошибка закрытия файла, -2 - ошибка записи в файл
int write_stack_in_file(char filename[], struct Number *top){
    FILE *f_open = fopen(filename, "a");
    if (f_open == NULL) {
        return 0;
    }
    int correct = 1;
    struct Number *current_top = top;

    while (current_top != NULL) {
        if (fprintf(f_open, "%lld", current_top->a) < 0) {
            correct = -2;
            break;
        }
        if ((current_top = current_top->next) != NULL) {
            if (fprintf(f_open, " ") < 0) {
                correct = -2;
                break;
            }
        } else {
            if (fprintf(f_open, "\n") < 0) {
                correct = -2;
                break;
            }   
        }
    }

    if (fclose(f_open) == EOF && correct == 1) {
        correct = -1;
    }
    return correct;
}


// 1 - все записано в файл; 0/-1 - ошибка открытия/закрытия; -2 - ошибка записи в файл
int simple_generate_test_file(char filename[], long long numbers_amount){
    FILE *f_open = fopen(filename, "w");
    if (f_open == NULL) {
        return 0;
    }
    srand(42);
    int correct = 1;
    int curr_num;
    for (long long i = 0; i < numbers_amount; i++){
        curr_num = rand();
        if (fprintf(f_open, "%d", curr_num) < 0) {
            correct = -2;
            break;
        }
        if (i != numbers_amount - 1) {
            if (fprintf(f_open, " ") < 0) {
                correct = -2;
                break;
            }
        } else if (fprintf(f_open, "\n") < 0) {
            correct = -2;
        }
    }
    if (fclose(f_open) == EOF && correct == 1) {
        correct = -1;
    }
    return correct;
}


// Проверка перед передачей в функцию в main:
// if (down_lim < INT_MIN || up_lim > INT_MAX || down_lim > up_lim) {
//     fprintf(stderr, "Некорректные границы генерации\n");
//     return EXIT_FAILURE;
// }

// 1 - все записано в файл; 0/-1 - ошибка открытия/закрытия; -2 - ошибка записи в файл; -3 - границы недостижимы
int generate_test_file(char filename[], long long numbers_amount, int seed, int up_lim, int down_lim){
    long long width = (long long)up_lim - down_lim + 1;
    if (width > (long long)RAND_MAX + 1) {
        return -3;
    }
    FILE *f_open = fopen(filename, "w");
    if (f_open == NULL) {
        return 0;
    }
    srand(seed);
    int correct = 1;
    int curr_num;
    for (long long i = 0; i < numbers_amount; i++){
        curr_num = (rand() % (up_lim + 1 - down_lim))  + down_lim;
        if (fprintf(f_open, "%d", curr_num) < 0) {
            correct = -2;
            break;
        }
        if (i != numbers_amount - 1) {
            if (fprintf(f_open, " ") < 0) {
                correct = -2;
                break;
            }
        } else if (fprintf(f_open, "\n") < 0) {
            correct = -2;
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


// 1 - *top и *second_top указывают на 2 новых половины, *n_1 и *n_2 - их размеры, 0 - ошибка malloc'a в push()
int devide_stack(struct Number **top, struct Number **second_top, size_t n, size_t *n_1, size_t *n_2){
    long long new_num;
    *n_2 = n / 2;
    *n_1 = n - *n_2;
    for (size_t i = 0; i < *n_2; i++){
        pop(&new_num, top);
        if (push(new_num, second_top) == 0) {
            free_stack(top);
            free_stack(second_top);
            return 0;
        }
    }
    return 1;
}


// 1 - отсортированный список в sorted_top, 0 - ошибка malloc'а в push()
int merge_sort_stack(struct Number **top, struct Number **sorted_top, const size_t n){
    size_t curr_n = n, n_1, n_2;
    struct Number *sec_top = NULL;

    if (n == 1) {
        *sorted_top = *top;
        *top = NULL;
        return 1;
    }

    if (devide_stack(top, &sec_top, curr_n, &n_1, &n_2) == 0) {
        return 0;
    }
    struct Number *sort_1 = NULL, *sort_2 = NULL;

    if (merge_sort_stack(top, &sort_1, n_1) == 0) {
        free_stack(&sec_top);
        return 0;
    }
    if (merge_sort_stack(&sec_top, &sort_2, n_2) == 0) {
        free_stack(&sort_1);
        return 0;
    }

    struct Number *temp_top = NULL;
    if (merge_2_stack(&sort_1, &sort_2, &temp_top, sorted_top) != 1) {
        return 0;
    }
    return 1;
}


// 1 - скопировано в new_top; 0 - ошибка malloc'а при push()
int copy_stack(struct Number **top, struct Number **new_top){
    struct Number *current_top = *top;
    struct Number *temp_top = NULL;
    while (current_top != NULL) {
        if (push(current_top->a, &temp_top) == 0) {
            free_stack(&temp_top);
            return 0;
        }
        current_top = current_top->next;
    }
    long long new_num;
    while (pop(&new_num, &temp_top) != 0) {
        if (push(new_num, new_top) == 0) {
            free_stack(new_top);
            free_stack(&temp_top);
            return 0;
        }
    }
    return 1;
}


// 1 - все ок; 0/-1/-2 - ошибка открытия/закрытия/чтения; -3 - переполнение длины result, -4/-5 - ошибка realloc'а/malloc'а; -6 - в файле <2 строк
int print_2_rows_from_file(char filename[], char buf[], int size){
    FILE *f_open = fopen(filename, "r");
    if (f_open == NULL) {
        return 0;
    }
    int correct = 1, end_of_file = 0;

    char *previous = NULL, *last = NULL;
    while (correct == 1 && end_of_file == 0) {
        char *result = malloc(sizeof *result);
        if (result == NULL) {
            correct = -4;
            break;
        }
        *result = '\0';
        size_t len_res = 1;

        while (1) {
            if (fgets(buf, size, f_open) == NULL) {
                if (ferror(f_open)) {
                    correct = -2;
                } else {
                    end_of_file = 1;
                    free(result);
                }
                break;
            }

            size_t len = strlen(buf);
            if (buf[len - 1] == '\n') {
                buf[len - 1] = '\0';
                if (len_res > SIZE_MAX - len + 1) {
                    correct = -3;
                    break;
                }

                char *q = realloc(result, len_res + len - 1);
                if (q == NULL) {
                    correct = -5;
                    break;
                }
                result = q;
                len_res += len - 1;

                strcat(result, buf);
                break;
            } else {
                if (len_res > SIZE_MAX - len) {
                    correct = -3;
                    break;
                }

                char *q = realloc(result, len_res + len);
                if (q == NULL) {
                    correct = -5;
                    break;
                }
                result = q;
                len_res += len;

                strcat(result, buf);
            }
        }
        if (correct == 1 && !end_of_file) {
            free(previous);
            previous = last;
            last = result;
        }
    }

    if (fclose(f_open) == EOF) {
        return -1;
    }
    if (correct != 1) {
        return correct;
    }
    if (previous != NULL && last != NULL) {
        printf("Предыдущий введённый ряд:\n%s\n", previous);
        printf("Отсортированный ряд:\n%s\n", last);
        free(previous);
        free(last);
        return 1;
    }
    free(previous);
    free(last);
    return -6;
}



