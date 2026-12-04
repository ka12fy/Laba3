#include "draft.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>


int main(int argc, char *argv[]){
    int finish_code = FINISH_OK;
    if (argc == 1){
        char desire = 'y';
        char line[BUF_MAX];

        while (finish_code == 0 && (desire == 'y' || desire == 'Y')) {
            struct Number *top = NULL;
            size_t size_of_stack = 0;
            size_t len_res = 1;
            char *result = malloc(sizeof *result);
            if (result == 0) {
                finish_code = MALLOC_ERROR;
                break;
            }
            *result = '\0';

            printf("Введите ряд целых чисел для сортировки через пробел:\n");
            read_line(line, BUF_MAX, &result, &len_res, stdin, &finish_code);
            read_buf(result, &top, &size_of_stack, &finish_code);
            free(result);
            if (finish_code != FINISH_OK) {
                free_stack(&top);
                break;
            }

            printf("Введённый ряд:\n");
            print_stack(top, &finish_code);

            printf("Выберите действие с введённым рядом:\n");
            printf("1 - поменять один из элементов списка\n2 - отсортировать список\n");
            printf("Введите 1 или 2:\n");
            int action = 0;
            peak_action_1or2(line, &action, &finish_code);
            if (finish_code == FINISH_OK && action == 1) {
                char local_desire = 'y';
                while (finish_code == FINISH_OK && (local_desire == 'y' || local_desire == 'Y')) {
                    printf("Введите пару чисел вида \"<номер элемента> <новое значение>\"\n");
                    enter_new_element(line, &top, size_of_stack, &finish_code);
                    enter_y_or_Y(line, &local_desire, &finish_code);
                }
            }

            write_stack_in_file("result.txt", &top, &finish_code);
            if (finish_code != FINISH_OK) {
                free_stack(&top);
                break;
            }
            printf("Ряд успешно записан в файл \"result.txt\"\n");
            printf("Выберите метод сортировки:\n1 - сортировка вставкой\n2 - сортировка слиянием\n");
            peak_action_1or2(line, &action, &finish_code);
            if (finish_code != FINISH_OK) {
                break;
            }
            switch (action) {
                case 1:

            }
    }
}