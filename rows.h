#ifndef ROWS_H
#define ROWS_H

#include <stddef.h>

struct Number {
    long long a;
    struct Number *next;
};
void push(long long new_num, struct Number **top, int *finish_code);
int pop(long long *pulled_num, struct Number **top, int *finish_code);

void edit_number(struct Number **top, size_t item_number, long long new_num, int *finish_code);
void free_stack(struct Number **top);
void copy_stack(struct Number **top, struct Number **new_top, int *finish_code);

void insert_sort_stack(struct Number **new_top, struct Number **old_top, int *finish_code);
void merge_2_stack(struct Number **top_1, struct Number **top_2, struct Number **sorted_top, int *finish_code);
void devide_stack(struct Number **top, struct Number **second_top, size_t n, size_t *n_1, size_t *n_2, int *finish_code);
void merge_sort_stack(struct Number **top, struct Number **sorted_top, const size_t n, int *finish_code);


#endif