#ifndef DRAFT_H
#define DRAFT_H

#include <stddef.h>
#include <stdio.h>
#include "finish_codes.h"

#define BUF_MAX 100

struct Number;

void read_short_line(char buf[], int size, int *finish_code);
void peak_action_1or2(char buf[], int *action, int *finish_code);
void read_line(char buf[], int size, char **result, size_t *len_res, FILE *stream, int *finish_code);
void enter_row_of_numbers(char buf[], char **result, size_t *len_res, FILE *stream, int *finish_code);
void enter_y_or_Y(char buf[], char *desire, int *finish_code);
void enter_new_element(char buf[], struct Number **top, size_t size_of_stack, int *finish_code);
void read_buf(char *result, struct Number **top, size_t *n, int *finish_code);

void push(long long new_num, struct Number **top, int *finish_code);
int pop(long long *pulled_num, struct Number **top, int *finish_code);
void print_stack(const struct Number *top, int *finish_code);
void edit_number(struct Number *top, long long item_number, long long new_num, int *finish_code);
void fixed_edit_number(struct Number *top, long long item_number, long long new_num, int *finish_code);
void free_stack(struct Number **top);
void copy_stack(struct Number **top, struct Number **new_top, int *finish_code);

void insert_sort_stack(struct Number **new_top, struct Number **old_top, int *finish_code);
void merge_2_stack(struct Number **top_1, struct Number **top_2, struct Number **sorted_top, int *finish_code);
void devide_stack(struct Number **top, struct Number **second_top, size_t n, size_t *n_1, size_t *n_2, int *finish_code);
void merge_sort_stack(struct Number **top, struct Number **sorted_top, const size_t n, int *finish_code);

void write_stack_in_file(char filename[], struct Number *top, int *finish_code);
void print_2_rows_from_file(char filename[], char buf[], int size, int *finish_code);

void simple_generate_test_file(char filename[], long long numbers_amount, int *finish_code);
void generate_test_file(char filename[], long long numbers_amount, int seed, int up_lim, int down_lim, int *finish_code);
void generate_6_rows_file(int *finish_code);

#endif
