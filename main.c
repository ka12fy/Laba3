#include "draft.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>


int main(int argc, char *argv[]){
    if (argc == 1){
        char desire = 'y';
        char line[BUF_MAX];
        char *result = malloc(sizeof *result);
        size_t len_res = 1;
        int res_of_func;

        while (desire == 'y' || desire == 'Y'){
            printf("Введите ряд целых чисел для сортировки через пробел:\n");
            if (res_of_func = enter_row_of_numbers(line, &result, &len_res, stdin) != 1) {
                printf("Программа завершает работу.\n");
                return 0;
            }
            struct Number *top;
            size_t size_of_stack;
            if ((res_of_func = read_buf(result, &top, &size_of_stack)) != 0) {
                switch (res_of_func){
                    case -3:
                        printf("Слишком большое кол-во элементов (переполнение счётчика).\n");
                        break;
                    case -2:
                        printf("Слишком большое число (переполнение llong).\n");
                        break;
                    case -1:
                        printf("Ошибка выделения памяти (через malloc).\n");
                        break;
                    case 1:
                    case 2:
                        printf("Некорректный ввод (введите непустую строку из чисел через пробел).\n");
                        break;
                }
                break;
            }
            printf("Введённый ряд:\n");
            print_stack(top);

            printf("Выберите действие с введённым рядом:\n");
            printf("1 - поменять один из элементов списка\n2 - отсортировать список\n");
            printf("Введите 1 или 2:\n");
            int action;
            if (peak_action_1or2(line, &action) == 0) {
                return 0;
            }
            if (action == 1) {
                
            }
        }
        
        
        
    }
}