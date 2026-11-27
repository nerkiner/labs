#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "array_utils.h"

#define LINE_MAX_LEN 4096
static void clear_rest_of_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static void swap_int(int *x, int *y)
{
    int t = *x;
    *x = *y;
    *y = t;
}

static const char *skip_spaces(const char *p)
{
    while (isspace((unsigned char)*p))
        p++;
    return p;
}


int array_input(int *a, int max_size, int *n, char trace)
{
    char line[LINE_MAX_LEN];

    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\nEnd of input. Exiting.\n");
        exit(1);
    }

    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
        line[--len] = '\0';
    } else if (len == sizeof line - 1) { /* no newline: the line did not fit */
        clear_rest_of_line();
        printf("Error: the input line is too long.\n");
        return 0;
    }
    while (len > 0 && isspace((unsigned char)line[len - 1]))
        line[--len] = '\0';

    const char *p = skip_spaces(line);
    if (*p != '[') {
        printf("Error: the array must start with '['.\n");
        return 0;
    }
    if (len == 0 || line[len - 1] != ']') {
        printf("Error: the array must end with ']'.\n");
        return 0;
    }
    line[len - 1] = '\0'; 
    p++;

    int count = 0;
    for (;;) {
        p = skip_spaces(p);
        if (*p == '\0') {
            if (count == 0)
                printf("Error: the array is empty.\n");
            else
                printf("Error: an element is missing after the last comma.\n");
            return 0;
        }
        if (count >= max_size) {
            printf("Error: too many elements, the maximum is %d.\n", max_size);
            return 0;
        }

        char *end;
        errno = 0;
        long v = strtol(p, &end, 10);
        if (end == p) {
            printf("Error: invalid element near \"%.10s\".\n", p);
            return 0;
        }
        if (errno == ERANGE || v < INT_MIN || v > INT_MAX) {
            printf("Error: a number is out of the int range.\n");
            return 0;
        }
        a[count++] = (int)v;
        if (trace == 't')
            printf("Parsed element #%d: %d\n", count, (int)v);

        p = skip_spaces(end);
        if (*p == '\0')
            break;
        if (*p != ',') {
            printf("Error: expected ',' between elements, found \"%.10s\".\n", p);
            return 0;
        }
        p++; /* skip the comma */
    }

    *n = count;
    return 1;
}

void array_print(const int *a, int n, char trace)
{
    int max_len = 0;
    for (int i = 0; i < n; i++) {
        int l = snprintf(NULL, 0, "%d", a[i]); /* length including the sign */
        if (l > max_len)
            max_len = l;
    }
    int width = max_len + 1;

    printf("[");
    for (int i = 0; i < n; i++) {
        if (i > 0)
            printf(",");
        printf("%*d", width, a[i]);
    }
    printf("]\n");

    if (trace == 't')
        printf("(elements: %d, field width: %d)\n", n, width);
}

void bubble_sort(int *a, int n, char trace)
{
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - pass; j++) {
            if (a[j] > a[j + 1]) {
                swap_int(&a[j], &a[j + 1]);
                swapped = 1;
            }
        }
        if (trace == 't') {
            printf("Pass %d: ", pass + 1);
            array_print(a, n, 'f');
        }
        if (!swapped) /* already sorted, stop early */
            break;
    }
}

void insertion_sort(int *a, int n, char trace)
{
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
        if (trace == 't') {
            printf("Step %d (inserted %d): ", i, key);
            array_print(a, n, 'f');
        }
    }
}

static void quick_rec(int *a, int n, int lo, int hi, char trace)
{
    int i = lo, j = hi;
    int pivot = a[(lo + hi) / 2];

    while (i <= j) {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j) {
            swap_int(&a[i], &a[j]);
            i++;
            j--;
        }
    }

    if (trace == 't') {
        printf("Partition [%d..%d], pivot = %d: ", lo, hi, pivot);
        array_print(a, n, 'f');
    }

    if (lo < j)
        quick_rec(a, n, lo, j, trace);
    if (i < hi)
        quick_rec(a, n, i, hi, trace);
}

void quick_sort(int *a, int n, char trace)
{
    if (n > 1)
        quick_rec(a, n, 0, n - 1, trace);
}
