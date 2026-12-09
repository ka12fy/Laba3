#include "rows.h"
#include "finish_codes.h"
#include <stdlib.h>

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


// Передавать уже проверенный номер
void edit_number(struct Number **top, size_t item_number, long long new_num, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    struct Number *temp_top = NULL;
    long long curr_num;
    for (size_t i = 0; i < (item_number - 1); i++){
        pop(&curr_num, top, finish_code);
        push(curr_num, &temp_top, finish_code);
    }
    pop(&curr_num, top, finish_code);
    push(new_num, &temp_top, finish_code);
    for (size_t i = 0; i < item_number; i++){
        pop(&curr_num, &temp_top, finish_code);
        push(curr_num, top, finish_code);
    }
    if (*finish_code != FINISH_OK) {
        free_stack(top);
        free_stack(&temp_top);
    }
}


// Освобождает все узлы списка и значение *top
void free_stack(struct Number **top){
    long long curr_num;
    int loc_finish_code = FINISH_OK;
    while (pop(&curr_num, top, &loc_finish_code) != 0) {
    }
}


void copy_stack(struct Number **top, struct Number **new_top, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    long long curr_num;
    struct Number *temp_top = NULL;
    while (pop(&curr_num, top, finish_code) != 0) {
        push(curr_num, &temp_top, finish_code);
    }
    while (pop(&curr_num, &temp_top, finish_code) != 0) {
        push(curr_num, new_top, finish_code);
        push(curr_num, top, finish_code);
    }
    if (*finish_code != FINISH_OK) {
        free_stack(&temp_top);
        free_stack(new_top);
        free_stack(top);
        return;
    }
}


void insert_sort_stack(struct Number **new_top, struct Number **old_top, int *finish_code){
    if (*finish_code != FINISH_OK) {
        return;
    }
    long long curr_num;
    
    struct Number *temp_top = NULL;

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
        long long temp_num;

        while (pop(&temp_num, new_top, finish_code) != 0) {
            if (curr_num <= temp_num) {
                push(temp_num, new_top, finish_code);
                break;
            }
            push(temp_num, &temp_top, finish_code);
        }
        push(curr_num, new_top, finish_code);

        while (pop(&temp_num, &temp_top, finish_code) != 0) {
            push(temp_num, new_top, finish_code);
        }
        
        if (*finish_code != FINISH_OK) {
            free_stack(&temp_top);
            free_stack(new_top);
            free_stack(old_top);
            return;
        }

        res_of_pop = pop(&curr_num, old_top, finish_code);
    }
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


