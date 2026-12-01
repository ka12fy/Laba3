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


// 1 = число записано в новую структуру, top указывает на ее адрес; 0 = ошибка malloc'а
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


// 0 = top указывает на NULL (стек уже пуст); 1 = достали номер, в top - адрес новой вершины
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


// -2 = переполнение; -1 = ошибка malloc'а; 1 = не все в result - числа
int read_buf(char *result, struct Number **top){
    char *begin = result;
    char *end;
    int mistake = 0;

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
            }
            begin = end;
        } else {
            mistake = 1;
        }
    }

    return mistake;
}










