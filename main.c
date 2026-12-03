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

        printf("Введите ряд чисел для сортировки через пробел:\n");
        if (res_of_func = read_line(line, BUF_MAX, &result, &len_res, stdin) != 1) {
            switch (res_of_func){
                case 0:
                    printf("Ошибка выделения памяти (через realloc).\n");
                    break;
                case -1:
                    printf("Введён EOF, программа завершает работу.\n");
                    break;
                case -2:
                    printf("Превышен лимит допустимой длины строки (size_t).\n");
                    break;
                case -3:
                    printf("Ошибка чтения введенной строки (stdin).\n");
                    break;
            }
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
        }
        printf("Введённый ряд:\n");
        print_stack(top);
        
        
    }
}