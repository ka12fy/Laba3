#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include <stddef.h>

#define BUF_MAX 100

struct Number;

void read_short_line(char buf[], int size, int *finish_code);
void peak_action_1or2(char buf[], int *action, int *finish_code);
void read_line(char buf[], int size, char **result, size_t *len_res, FILE *stream, int *finish_code);
void enter_y_or_Y(char buf[], char *desire, int *finish_code);
void enter_new_element(char buf[], struct Number **top, size_t size_of_stack, int *finish_code);
void read_buf(char *result, struct Number **top, size_t *n, int *finish_code);

void print_stack(const struct Number *top, int *finish_code);
void write_stack_in_file(char filename[], struct Number *top, int *finish_code);
void print_2_rows_from_file(char filename[], char buf[], int size, int *finish_code);

void simple_generate_test_file(char filename[], long long numbers_amount, int *finish_code);
void generate_test_file(char filename[], long long numbers_amount, int seed, int up_lim, int down_lim, int *finish_code);
void generate_6_test_files(int *finish_code);

#endif