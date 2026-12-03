#ifndef DRAFT_H
#define DRAFT_H
#define BUF_MAX 100

#include <stddef.h>
#include <stdio.h>

struct Number{
    long long a;
    struct Number *next;
};

int read_line(char buf[], int size, char **result, size_t *len_res, FILE *stream);
int enter_row_of_numbers(char buf[], char **result, size_t *len_res, FILE *stream);
int read_buf(char *result, struct Number **top, size_t *n);
int peak_action_1or2(char buf[], int *action);

int push(long long new_num, struct Number **top);
int pop(long long *pulled_num, struct Number **top);
void print_stack(const struct Number *top);
void edit_number(struct Number *top, long long item_number, long long new_num);
void free_stack(struct Number **top);
int copy_stack(struct Number **top, struct Number **new_top);

int insert_sort_stack(struct Number **new_top, struct Number **old_top);
int merge_2_stack(struct Number **top_1, struct Number **top_2,
                  struct Number **new_top, struct Number **sorted_top);
int devide_stack(struct Number **top, struct Number **second_top,
                 size_t n, size_t *n_1, size_t *n_2);
int merge_sort_stack(struct Number **top, struct Number **sorted_top, size_t n);

int write_result_in_file(char filename[], char *result, size_t len_res);
int write_stack_in_file(char filename[], struct Number *top);
int print_2_rows_from_file(char filename[], char buf[], int size);

int simple_generate_test_file(char filename[], long long numbers_amount);
int generate_test_file(char filename[], long long numbers_amount,
                       int seed, int up_lim, int down_lim);

#endif