#ifndef ARRAY_UTILS_H
#define ARRAY_UTILS_H

#define ARRAY_MAX_SIZE 100

int array_input(int *a, int max_size, int *n, char trace);
void array_print(const int *a, int n, char trace);

void bubble_sort(int *a, int n, char trace);
void insertion_sort(int *a, int n, char trace);
void quick_sort(int *a, int n, char trace);

#endif
