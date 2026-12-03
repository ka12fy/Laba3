// Функция, считывающая по одному числу long long записывающая его в новую struct
// int read_long_long(char **buf, int *capacity){
//     int c;
//     while ((c = getchar()) != ' ' || c != '\t' || c != '\n' || c != '')
// }



// // 1 - записано в buf, 0 - не вошлось в size, -1 - EOF   ---------   неактуально
// int read_line(char buf[], int size, char **result, long long *len_res){
//     while (1) {
//         if (fgets(buf, size, stdin) == NULL) {
//             return -1;
//         }

//         int len = (int)strlen(buf);
//         if (len > 0 && buf[len - 1] == '\n') {
//             buf[len - 1] = '\0';

//             char *q = realloc(*result, (sizeof *q) * (*len_res + len));
//             if (q == NULL) {
//                 return 0;
//             }
//             *result = q;
//             *len_res += len;

//             strcat(*result, buf);
//             return 1;
//         } else {
//             char *q = realloc(*result, (sizeof *q) * (*len_res + len));
//             if (q == NULL) {
//                 return 0;
//             }
//             *result = q;

//             strcat(*result, buf);
//         }

//         // int extra = 0;
//         // scanf("%*[ \t]");
//         // scanf("%*1[^\n]%n", &extra);
//         // scanf("%*[^\n]");
//         // scanf("%*1[\n]");

//         // return extra ? 0:1;
//     }
// }



// // -2 = переполнение; -1 = ошибка realloc'а; 1 = не все в buf - числа
// int read_buf(char buf[], long long **a, int *size, int *capacity){
//     char *begin = buf;
//     char *end;
//     int mistake = 0;

//     // -2 = переполнение llong; -1 = ошибка realloc'а; 0 = все ок; 1 = некорректное число в строке
//     while (mistake == 0) {
//         errno = 0;
//         long long num = strtoll(begin, &end, 10);
        
//         if (errno == ERANGE) {
//             mistake = -2;
//             break;
//         }

//         if (begin == end) {
//             while (*begin == ' ' || *begin == '\t') {
//                 begin++;
//             }
//             if (*begin != '\0') {
//                 mistake = 1;
//             }
//             break;
//         }

//         if (*end == ' ' || *end == '\t' || *end == '\0') {
//             // if (*size == *capacity) {
//             //     long long *q = realloc(*a, (sizeof num) * (*size + 1));
//             //     if (q == NULL) {
//             //         mistake = -1;
//             //     }
//             //     *a = q;
//             //     *capacity += 1;
//             //     // q = NULL;
//             // }

//             // *(*a + *size) = num;
//             // *size += 1;

//             if (push(num, a, size, capacity) == 0) {
//                 mistake = -1;
//             }
//             begin = end;
//         } else {
//             mistake = 1;
//         }
//     }

//     return mistake;
// }



// int read_num(int *num, char buf[], char *new_end){
//     char *begin = buf;
//     char *end;
//     int mistake = 0;
//     while (mistake == 0) {
//         errno = 0;
//         long long num = strtoll(begin, &end, 10);
        
//         if (errno == ERANGE) {



// // Мб q = NULL прописать - ?
// // 1 = число записано в конец, capacity при необх. увеличено; 0 = ошибка realloc'а
// int push(long long new_num, long long **a, int *size, int *capacity){
//     if (*size == *capacity) {
//         long long *q = realloc(*a, (sizeof new_num) * (*size + 1));
//         if (q == NULL) {
//             return 0;
//         }
//         *a = q;
//         *capacity += 1;
//     }

//     *(*a + *size) = new_num;
//     *size += 1;
//     return 1;
// }



// // 0 = size < 1; 1 = все ок
// int pull(long long *pulled_num, long long *a, int *size){
//     if (*size < 1) {
//         return 0;
//     }
//     *pulled_num = *(a + *size - 1);
//     *size -= 1;
//     return 1;
// }



// // -2 = переполнение; -1 = ошибка realloc'а; 1 = не все в buf - числа
// int read_buf(char buf[], long long **a, int *size, int *capacity){
//     char *begin = buf;
//     char *end;
//     int mistake = 0;

//     // -2 = переполнение llong; -1 = ошибка realloc'а; 0 = все ок; 1 = некорректное число в строке
//     while (mistake == 0) {
//         errno = 0;
//         long long num = strtoll(begin, &end, 10);
        
//         if (errno == ERANGE) {
//             mistake = -2;
//             break;
//         }

//         if (begin == end) {
//             while (*begin == ' ' || *begin == '\t') {
//                 begin++;
//             }
//             if (*begin != '\0') {
//                 mistake = 1;
//             }
//             break;
//         }

//         if (*end == ' ' || *end == '\t' || *end == '\0') {
//             // if (*size == *capacity) {
//             //     long long *q = realloc(*a, (sizeof num) * (*size + 1));
//             //     if (q == NULL) {
//             //         mistake = -1;
//             //     }
//             //     *a = q;
//             //     *capacity += 1;
//             //     // q = NULL;
//             // }

//             // *(*a + *size) = num;
//             // *size += 1;

//             if (push(num, a, size, capacity) == 0) {
//                 mistake = -1;
//             }
//             begin = end;
//         } else {
//             mistake = 1;
//         }
//     }

//     return mistake;
// }



// // 1 - result записан в файл, 0 - ошибка отрытия файла, -1 - ошибка закрытия файла, -2 - ошибка записи в символа в файл
// int write_stack_in_file(char filename[], char *result, size_t len_res){
//     FILE *f_open = fopen(filename, "a");
//     if (f_open == NULL) {
//         return 0;
//     }
//     int correct = 1;

//     int space = 1;
//     for (size_t i = 0; i < len_res; i++){
//         if (*(result + i) == ' ' || *(result + i) == '\t') {
//             if (space == 0) {
//                 space = 1;
//                 if (fputc(' ', f_open) == EOF) {
//                     correct = -2;
//                     break;
//                 }
//             }
//         } else if (*(result + i) == '\0') {
//             if (fputc('\n', f_open) == EOF) {
//                 correct = -2;
//                 break;
//             }
//         } else {
//             if (fputc(*(result + i), f_open) == EOF) {
//                 correct = -2;
//                 break;
//             }
//             space = 0;
//         }
//     }

//     if (fclose(f_open) == EOF) {
//         correct = -1;
//     }
//     return correct;
// }



// // 0 - ошибка malloc'а, 1 - новый отсортированный список, в new_top - его вершина
// int sort_stack(struct Number **new_top, struct Number **old_top){
//     long long curr_num;
//     int res_of_push, res_of_pop = pop(&curr_num, old_top);
//     while (res_of_pop != 0) {
//         res_of_push = push(curr_num, new_top);
//         if (res_of_push == 0) {
//             return 0;
//         }
//         res_of_pop = pop(&curr_num, old_top);
//     }
//     return 1;
// }



// // 0 - ошибка malloc'а, 1 - новый отсортированный список, в new_top - его вершина
// int sort_stack(struct Number **new_top, struct Number **old_top){
//     long long curr_num;
    
//     if (*old_top != NULL) {
//         struct Number *prev_next = (*old_top)->next;
//         int res_of_pop = pop(&curr_num, old_top);
//         int prev_is_null = 0;

//         while (res_of_pop != 0) {

//             while (curr_num > prev_next->a) {
                
//                 if (prev_next->next != NULL){
//                     prev_next = prev_next->next;
//                 } else {
//                     if (push(curr_num, &prev_next) == 0) {
//                         return 0;
//                     }
//                     prev_is_null = 1;
//                     break;
//                 }
//             }

//             if (prev_is_null != 1){
//                 if (push(curr_num, &prev_next) == 0) {
//                     return 0;
//                 }
//             }
            
//             prev_next = (*old_top)->next;
//             res_of_pop = pop(&curr_num, old_top);
//         }
//         return 1;

//     }



    
// }


// // 0 - ошибка malloc'а, 1 - новый отсортированный список, в new_top - его вершина
// int sort_stack(struct Number **new_top, struct Number **old_top){
//     long long curr_num;
//     struct Number **prev_next = &((*old_top)->next);
//     int res_of_pop = pop(&curr_num, old_top);
//     int prev_is_null = 0;

//     while (res_of_pop != 0) {
//         while (curr_num > (*prev_next)->a) {
//             if ((*prev_next)->next != NULL){
//                 prev_next = &((*prev_next)->next);
//             } else {
//                 if (push(curr_num, prev_next) == 0) {
//                     return 0;
//                 }
//                 prev_is_null = 1;
//                 break;
//             }
//         }

//         if (prev_is_null != 1){
//             if (push(curr_num, prev_next) == 0) {
//                 return 0;
//             }
//         }
        
//         res_of_pop = pop(&curr_num, old_top);
//     }
//     return 1;
// }



// // 0 - ошибка malloc'а, 1 - новый отсортированный список, в new_top - его вершина
// int sort_stack(struct Number **new_top, struct Number **old_top){
//     long long curr_num;
    
//     struct Number **prev_next;
//     int res_of_pop = pop(&curr_num, old_top);
//     if (res_of_pop != 0) {
//         if (push(curr_num, new_top) == 0) {      // Создали первый узел нового списка, new_top - его адрес
//             return 0;
//         } 
//     }
//     int prev_is_null = 0;
//     res_of_pop = pop(&curr_num, old_top);

//     while (res_of_pop != 0) {
        
//         prev_next = new_top;
//         while (curr_num > (*prev_next)->a) {

//             if ((*prev_next)->next != NULL){
//                 prev_next = &((*prev_next)->next);
//             } else {
//                 if (push(curr_num, &((*prev_next)->next)) == 0) {
//                     return 0;
//                 }
//                 prev_is_null = 1;
//                 break;
//             }
//         }

//         if (!prev_is_null){
//             if (push(curr_num, prev_next) == 0) {
//                 return 0;
//             }
//         }
//         prev_is_null = 0;

//         res_of_pop = pop(&curr_num, old_top);
//     }
//     return 1;
// }



// 0 - ошибка malloc'а при push() в new_top, -1 - ошибка malloc'а при push() в sorted_top, 1- все в sorted_top
// int merge_sort_stack(struct Number **top_1, struct Number **top_2, struct Number **new_top, struct Number **sorted_top){
//     long long curr_num_1, curr_num_2;

//     while (1) {
//         if (curr_num_1 == NULL) {
//             if (pop(&curr_num_1, top_1) == 0) {
//                 do {
//                     if (push(curr_num_2, new_top) == 0) {
//                         free_stack(top_2);
//                         free_stack(new_top);
//                         return 0;
//                     }
//                 } while (pop(&curr_num_2, top_2) != 0);

//                 // while (pop(&curr_num_2, top_2) != 0) {
//                 //     if (push(curr_num_2, new_top) == 0) {
//                 //         free_stack(top_2);
//                 //         free_stack(new_top);
//                 //         return 0;
//                 //     }
//                 // }
//                 break;
//             }
//         } else if (curr_num_2 == NULL) {
//             if (pop(&curr_num_2, top_2) == 0) {
//                 do {
//                     if (push(curr_num_1, new_top) == 0) {
//                         free_stack(top_1);
//                         free_stack(new_top);
//                         return 0;
//                     }
//                 } while (pop(&curr_num_1, top_1) != 0);

//                 // while (pop(&curr_num_1, top_1) != 0) {
//                 //     if (push(curr_num_1, new_top) == 0) {
//                 //         free_stack(top_1);
//                 //         free_stack(new_top);
//                 //         return 0;
//                 //     }
//                 // }
//                 break;
//             }
//         }
    
//         if (curr_num_1 <= curr_num_2) {
//             if (push(curr_num_1, new_top) == 0) {
//                 free_stack(top_1);
//                 free_stack(top_2);
//                 free_stack(new_top);
//                 return 0;
//             }
//             curr_num_1 = NULL;
//         } else {
//             if (push(curr_num_2, new_top) == 0) {
//                 free_stack(top_1);
//                 free_stack(top_2);
//                 free_stack(new_top);
//                 return 0;
//             }
//             curr_num_2 = NULL;
//         }
//     }

//     long long new_num;
//     while (pop(&new_num, new_top) != 0) {
//         if (push(new_num, sorted_top) == 0) {
//             free_stack(new_top);
//             free_stack(sorted_top);
//             return -2;
//         }
//     }
//     return 1;
// }



// 1 - отсортированный список в sorted_top, 0 - ошибка malloc'а в push()
// int merge_sort_stack(struct Number **top, struct Number **sorted_top, const size_t n){
//     size_t curr_n = n, n_1, n_2;
//     while (curr_n > 1) {
//         struct Number **sec_top;
//         int res_of_devide;

//         if ((res_of_devide = devide_stack(top, sec_top, curr_n, &n_1, &n_2)) == 0) {
//             return 0;
//         }
//         if (n_1 != 1) {
//             struct Number **sort_1;
//             if (merge_sort_stack(top, sort_1, n_1) == 0) {
//                 return 0;
//             }
//         }
//         if (n_2 != 1) {
//             struct Number **sort_2;
//             if (merge_sort_stack(top, sort_2, n_2) == 0) {
//                 return 0;
//             }
//         }
//     }

// }




// ЗАПИСЬ НАЧАЛЬНОГО СТЕКА

// // 0 = все в списке, n - кол-во эл-ов; -3/-2 = переполнение size_t/llong; -1 = ошибка malloc'а; 1 = не числа; 2 = пустая строка
// int read_buf(char *result, struct Number **top, size_t *n){
//     char *begin = result;
//     char *end;
//     int mistake = 0;
//     size_t amount_of_elements = 0;

//     // mistake: -2 = переполнение llong; -1 = ошибка malloc'а; 0 = все ок; 1 = некорректное число в строке; 2 = пустая строка
//     while (mistake == 0) {
//         errno = 0;
//         long long num = strtoll(begin, &end, 10);
//         if (errno == ERANGE) {
//             mistake = -2;
//             break;
//         }

//         if (begin == end) {
//             while (*begin == ' ' || *begin == '\t') {
//                 begin++;
//             }
//             if (*begin != '\0') {
//                 mistake = 1;
//             }
//             break;
//         }

//         if (*end == ' ' || *end == '\t' || *end == '\0') {
//             if (push(num, top) == 0) {
//                 mistake = -1;
//                 break;
//             }
//             if (amount_of_elements != SIZE_MAX) {
//                 amount_of_elements += 1;
//             } else {
//                 mistake = -3;
//             }
//             begin = end;
//         } else {
//             mistake = 1;
//         }
//     }

//     if (mistake != 0) {
//         free_stack(top);
//         amount_of_elements = 0;
//     } else if (amount_of_elements == 0) {
//         mistake = 2;
//     }
//     *n = amount_of_elements;
//     return mistake;
// }


// // Передавать уже проверенный номер
// void edit_number(struct Number *top, size_t n, size_t item_number, long long new_num){
//     struct Number *current_top = top;
//     for (size_t i = 0; i < (n - item_number); i++){
//         current_top = current_top->next;
//     }
//     current_top->a = new_num;
// }



// // 1 - все ок; 0/-1/-2 - ошибка открытия/закрытия/чтения; -3 - переполнение длины result, -4 - ошибка realloc'а
// int print_2_rows_from_file(char filename[], char buf[], int size, char **result){
//     FILE *f_open = fopen(filename, "r");
//     if (f_open == NULL) {
//         return 0;
//     }
//     int correct = 1, end_of_file = 0;

//     char *previous = NULL, *last = NULL;
//     while (correct == 1 && end_of_file == 0) {
//         previous = last;
//         last = *result;

//         size_t len_res = 1;
//         while (1) {
//             if (fgets(buf, size, f_open) == NULL) {
//                 if (ferror(f_open)) {
//                     correct = -2;
//                 } else {
//                     end_of_file = 1;
//                 }
//                 break;
//             }

//             size_t len = strlen(buf);
//             if (buf[len - 1] == '\n') {
//                 buf[len - 1] = '\0';
//                 if (len_res > SIZE_MAX - len + 1) {
//                     correct = -3;
//                     break;
//                 }

//                 char *q = realloc(*result, len_res + len - 1);
//                 if (q == NULL) {
//                     correct = -4;
//                     break;
//                 }
//                 *result = q;
//                 len_res += len - 1;

//                 strcat(*result, buf);
//                 break;
//             } else {
//                 if (len_res > SIZE_MAX - len) {
//                     correct = -3;
//                     break;
//                 }

//                 char *q = realloc(*result, len_res + len);
//                 if (q == NULL) {
//                     correct = -4;
//                     break;
//                 }
//                 *result = q;
//                 len_res += len;

//                 strcat(*result, buf);
//             }
//         }
//     }
//     if (fclose(f_open) == EOF) {
//         return -1;
//     }
//     if (correct != 1) {
//         return correct;
//     }
//     printf("Предыдущий введённый ряд:\n%s\n", previous);
//     printf("Отсортированный ряд:\n%s\n", *result);
//     return 1;
// }

