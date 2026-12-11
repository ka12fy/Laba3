#include "rows.h"
#include "input.h"
#include "finish_codes.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>



int main(int argc, char *argv[]){
    setlocale(LC_ALL, ".UTF-8");
    int finish_code = FINISH_OK;
    if (argc == 1) {
        char desire = 'y';
        char line[BUF_MAX];

        while (finish_code == FINISH_OK && (desire == 'y' || desire == 'Y')) {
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
            if (finish_code == INVALID_NUMBER ||
                finish_code == EMPTY_ROW ||
                finish_code == NUMBER_OUT_OF_RANGE) {
                free_stack(&top);
                printf("Введите непустой ряд целых чисел в диапазоне long long.\n");
                finish_code = FINISH_OK;
                continue;
            }
            if (finish_code != FINISH_OK) {
                free_stack(&top);
                break;
            }

            print_stack(top, &finish_code);

            printf("Выберите действие с введённым рядом:\n");
            printf("1 - поменять один из элементов списка\n2 - отсортировать список\n");
            printf("Введите 1 или 2:\n");
            int action = 0;
            peak_action_1or2(line, &action, &finish_code);
            if (finish_code == FINISH_OK && action == 1) {
                char local_desire = 'y';
                while (finish_code == FINISH_OK && (local_desire == 'y' || local_desire == 'Y')) {
                    print_stack(top, &finish_code);
                    printf("Введите пару чисел вида \"<номер элемента> <новое значение>\":\n");
                    enter_new_element(line, &top, size_of_stack, &finish_code);
                    printf("\nХотите изменить еще одно значние? (y/n)\n");
                    enter_y_or_Y(line, &local_desire, &finish_code);
                }
            }
            printf("Выберите метод сортировки:\n1 - сортировка вставкой\n2 - сортировка слиянием\n");
            peak_action_1or2(line, &action, &finish_code);
            if (finish_code != FINISH_OK) {
                free_stack(&top);
                break;
            }

            struct Number *original_stack = NULL;
            copy_stack(&top, &original_stack, &finish_code);
            struct Number *sorted_stack = NULL;

            clock_t start, end;
            switch (action) {
                case 1:
                    start = clock();
                    insert_sort_stack(&sorted_stack, &top, &finish_code);
                    end = clock();
                    break;
                case 2:
                    start = clock();
                    merge_sort_stack(&top, &sorted_stack, size_of_stack, &finish_code);
                    end = clock();
                    break;
            }
            write_stack_in_file("result.txt", original_stack, &finish_code);
            free_stack(&original_stack);
            if (finish_code != FINISH_OK) {
                free_stack(&sorted_stack);
                break;
            }
            printf("Сортировка была произведена за %.8lf c.\n", (double)(end - start) / CLOCKS_PER_SEC);
            printf("\nИсходный ряд успешно записан в файл \"result.txt\"\n");
            print_stack(sorted_stack, &finish_code);
            write_stack_in_file("result.txt", sorted_stack, &finish_code);
            free_stack(&sorted_stack);
            if (finish_code != FINISH_OK) {
                break;
            }
            printf("Отсортированный ряд успешно записан в файл \"result.txt\"\n");
            printf("\nХотите выполнить программу ещё раз? (y/n)\n");
            enter_y_or_Y(line, &desire, &finish_code);
        }
    } else if (argc == 3) {
        if (strcmp(argv[1], "--file") == 0) {
            char line[BUF_MAX];
            print_2_rows_from_file(argv[2], line, BUF_MAX, &finish_code);
        } else {
            finish_code = INCORRECT_COMMAND;
        }
    } else if (argc == 2) {
        if (strcmp(argv[1], "--test") == 0) {
            char line[BUF_MAX];
            while (1) {
                generate_6_test_files(&finish_code);
                if (finish_code != FINISH_OK) {
                    break;
                }
                char *file_names[] = {"test1000.txt", "test2000.txt", "test5000.txt", "test10000.txt", "test20000.txt", "test60000.txt"};
                
                for (long long i = 0; i < 6; i++){
                    if (finish_code == FINISH_OK){
                        FILE *test_file = fopen(file_names[i], "r");
                        if (test_file == NULL) {
                            finish_code = FILE_OPEN_ERROR;
                            break;
                        }
                        struct Number *top = NULL;
                        size_t size_of_stack = 0;
                        size_t len_res = 1;
                        char *result = malloc(sizeof *result);
                        if (result == 0) {
                            finish_code = MALLOC_ERROR;
                            fclose(test_file);
                            break;
                        }
                        *result = '\0';
                        read_line(line, BUF_MAX, &result, &len_res, test_file, &finish_code);
                        if (fclose(test_file) == EOF && finish_code == FINISH_OK) {
                            finish_code = FILE_CLOSE_ERROR;
                        }
                        read_buf(result, &top, &size_of_stack, &finish_code);
                        free(result);
                        if (finish_code != FINISH_OK) {
                            free_stack(&top);
                            break;
                        }
                        struct Number *stack_for_merge = NULL;
                        copy_stack(&top, &stack_for_merge, &finish_code);
                        struct Number *sorted_1 = NULL, *sorted_2 = NULL;
                        clock_t start_1 = clock();
                        insert_sort_stack(&sorted_1, &top, &finish_code);
                        clock_t end_1 = clock();
                        double delta_insert = (double)(end_1 - start_1) / CLOCKS_PER_SEC;
                        clock_t start_2 = clock();
                        merge_sort_stack(&stack_for_merge, &sorted_2, size_of_stack, &finish_code);
                        clock_t end_2 = clock();
                        double delta_merge = (double)(end_2 - start_2) / CLOCKS_PER_SEC;
                        if (finish_code == FINISH_OK) {
                            printf("Время сортировки %zu чисел:\nМетодом вставки: %.10lf с.; Методом слияния: %.10lf с.\n", size_of_stack, delta_insert, delta_merge);
                        }
                        free_stack(&top);
                        free_stack(&sorted_1);
                        free_stack(&sorted_2);
                        free_stack(&stack_for_merge);
                    } else {
                        break;
                    }
                }
                break;
            }
        } else {
            finish_code = INCORRECT_COMMAND;
        }
    } else if (argc == 4) {
        if ((strcmp(argv[1], "--test") == 0) && (strcmp(argv[2], "sev") == 0) && (strcmp(argv[3], "times") == 0)) {
            char line[BUF_MAX];
            while (1) {
                generate_6_test_files(&finish_code);
                if (finish_code != FINISH_OK) {
                    break;
                }
                char *file_names[] = {"test1000.txt", "test2000.txt", "test5000.txt", "test10000.txt", "test20000.txt", "test60000.txt"};
                
                clock_t start, end;
                double glob_merge_delta, glob_insert_delta;
                for (long long j = 0; j < 7; j++){
                    printf("Запуск %lld:\n", j + 1);

                    for (long long i = 3; i < 4; i++){
                        if (finish_code == FINISH_OK){
                            
                            FILE *test_file = fopen(file_names[i], "r");
                            if (test_file == NULL) {
                                finish_code = FILE_OPEN_ERROR;
                                break;
                            }
                            struct Number *top = NULL;
                            size_t size_of_stack = 0;
                            size_t len_res = 1;
                            char *result = malloc(sizeof *result);
                            if (result == 0) {
                                finish_code = MALLOC_ERROR;
                                fclose(test_file);
                                break;
                            }
                            *result = '\0';
                            read_line(line, BUF_MAX, &result, &len_res, test_file, &finish_code);
                            if (fclose(test_file) == EOF && finish_code == FINISH_OK) {
                                finish_code = FILE_CLOSE_ERROR;
                            }
                            read_buf(result, &top, &size_of_stack, &finish_code);
                            free(result);
                            if (finish_code != FINISH_OK) {
                                free_stack(&top);
                                break;
                            }
                            struct Number *stack_for_merge = NULL;
                            copy_stack(&top, &stack_for_merge, &finish_code);
                            struct Number *sorted_1 = NULL, *sorted_2 = NULL;
                            clock_t start_1 = clock();
                            insert_sort_stack(&sorted_1, &top, &finish_code);
                            clock_t end_1 = clock();
                            double delta_insert = (double)(end_1 - start_1) / CLOCKS_PER_SEC;
                            clock_t start_2 = clock();
                            merge_sort_stack(&stack_for_merge, &sorted_2, size_of_stack, &finish_code);
                            clock_t end_2 = clock();
                            double delta_merge = (double)(end_2 - start_2) / CLOCKS_PER_SEC;
                            if (j == 0) {
                                glob_insert_delta = - delta_insert;
                                glob_merge_delta = - delta_merge;
                            } else if (j == 6) {
                                glob_insert_delta += delta_insert;
                                glob_merge_delta += delta_merge;
                            }
                            if (finish_code == FINISH_OK) {
                                printf("Время сортировки %zu чисел:\nМетодом вставки: %.10lf с.; Методом слияния: %.10lf с.\n", size_of_stack, delta_insert, delta_merge);
                            }
                            
                            free_stack(&top);
                            free_stack(&sorted_1);
                            free_stack(&sorted_2);
                            free_stack(&stack_for_merge);
                        } else {
                            break;
                        }
                    }
                    if (j == 6) {
                        printf("Изменение времени сортировки:\n");
                        printf("Вставкой: %.10lf с.\n", glob_insert_delta);
                        printf("Слиянием: %.10lf с.\n", glob_merge_delta);
                    }
                    // break;
                }
                break;
            }
        } else {
            finish_code = INCORRECT_COMMAND;
        }
    } else {
        finish_code = INCORRECT_COMMAND;
    }
    switch (finish_code) {
        case FINISH_OK:
            return EXIT_SUCCESS;
        case ENTER_EOF:
            printf("\nВведён EOF, программа завершает работу.\n");
            return EXIT_SUCCESS;
        case MALLOC_ERROR:
            printf("Ошибка выделения памяти (через malloc).\n");
            break;
        case REALLOC_ERROR:
            printf("Ошибка выделения памяти (через realloc).\n");
            break;
        case READ_ERROR:
            printf("Ошибка чтения введённой строки.\n");
            break;
        case LINE_SIZE_OVERFLOW:
            printf("Превышен лимит допустимой длины строки (size_t).\n");
            break;
        case STACK_SIZE_OVERFLOW:
            printf("Слишком большое кол-во элементов (переполнение счётчика).\n");
            break;
        case NUMBER_OUT_OF_RANGE:
            printf("Слишком большое число (переполнение llong).\n");
            break;
        case INVALID_NUMBER:
        case EMPTY_ROW:
            printf("Некорректный ввод (введите непустую строку из чисел через пробел).\n");
            break;
        case FILE_OPEN_ERROR:
            printf("Ошибка открытия файла.\n");
            break;
        case FILE_WRITE_ERROR:
            printf("Ошибка записи в файл.\n");
            break;
        case FILE_CLOSE_ERROR:
            printf("Ошибка закрытия файла.\n");
            break;
        case INCORRECT_COMMAND:
            printf("Введена некорректная команда запуска программы.\n");
            break;
        case NOT_ENOUGH_ROWS:
            printf("В файле меньше двух полных строк.\n");
            break;
        case GENERATION_RANGE_ERROR:
            printf("Некорректные или недостижимые границы генерации.\n");
            break;
        default:
            printf("Программа завершила работу с кодом %d.\n", finish_code);
            break;
    }
    return EXIT_FAILURE;
}