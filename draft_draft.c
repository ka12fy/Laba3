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