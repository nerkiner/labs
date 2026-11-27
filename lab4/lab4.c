#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "array_utils.h"


static void clear_input(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static int read_int(const char *prompt, int min, int max)
{
    int x;
    for (;;) {
        printf("%s", prompt);
        int r = scanf("%d", &x);
        if (r == EOF) {
            printf("\nEnd of input. Exiting.\n");
            exit(1);
        }
        if (r != 1) {
            printf("Error: an integer is required.\n");
            clear_input();
            continue;
        }
        clear_input();
        if (x < min || x > max) {
            printf("Error: the number must be between %d and %d.\n", min, max);
            continue;
        }
        return x;
    }
}


static int depth = 0;

static long long ackermann(long long m, long long n, char trace)
{
    long long res;
    int indent = (depth < 30) ? depth * 2 : 60;

    if (trace == 't')
        printf("%*scall   A(%lld, %lld)\n", indent, "", m, n);

    depth++;
    if (m == 0)
        res = n + 1;
    else if (n == 0)
        res = ackermann(m - 1, 1, trace);
    else
        res = ackermann(m - 1, ackermann(m, n - 1, trace), trace);
    depth--;

    if (trace == 't')
        printf("%*sreturn A(%lld, %lld) = %lld\n", indent, "", m, n, res);
    return res;
}

static int ackermann_args_ok(int m, int n, char trace)
{
    int ok;
    if (trace == 't')
        ok = (m <= 3 && n <= 3);
    else
        ok = (m <= 2 && n <= 1000) || (m == 3 && n <= 10) || (m == 4 && n == 0);

    if (!ok) {
        printf("Error: these values are too large to compute safely");
        if (trace == 't')
            printf(" with trace (use m <= 3 and n <= 3)");
        else
            printf(" (allowed: m <= 2 with n <= 1000, m = 3 with n <= 10, or m = 4 with n = 0)");
        printf(".\n");
    }
    return ok;
}

static void task_ackermann(char trace)
{
    int m = read_int("Enter m (non-negative integer): ", 0, INT_MAX);
    int n = read_int("Enter n (non-negative integer): ", 0, INT_MAX);

    if (!ackermann_args_ok(m, n, trace))
        return;

    long long res = ackermann(m, n, trace);
    printf("A(%d, %d) = %lld\n", m, n, res);
}


typedef void (*sort_fn)(int *, int, char);

static void task_sort(sort_fn sort, const char *name, char trace)
{
    int a[ARRAY_MAX_SIZE];
    int n;

    printf("%s\n", name);
    printf("Enter an array in one line, e.g. [5, -3, 12, 7] (max %d elements):\n",
           ARRAY_MAX_SIZE);
    if (!array_input(a, ARRAY_MAX_SIZE, &n, trace))
        return;

    printf("Original array:\n");
    array_print(a, n, trace);

    sort(a, n, trace);

    printf("Sorted array:\n");
    array_print(a, n, trace);
}


int main(void)
{
    for (;;) {
        printf("\n==============================\n");
        printf("Lab 4\n");
        printf("Student: Malinovskiy Bogdan, group ITPM-126\n");
        printf("==============================\n");
        printf("1. Ackermann function (no trace)\n");
        printf("2. Ackermann function (with trace)\n");
        printf("3. Bubble sort (no trace)\n");
        printf("4. Bubble sort (with trace)\n");
        printf("5. Insertion sort (no trace)\n");
        printf("6. Insertion sort (with trace)\n");
        printf("7. Quick sort (no trace)\n");
        printf("8. Quick sort (with trace)\n");
        printf("0. Exit\n");

        int choice = read_int("Choose a menu item: ", 0, 8);
        printf("\n");

        switch (choice) {
            case 1: task_ackermann('f'); break;
            case 2: task_ackermann('t'); break;
            case 3: task_sort(bubble_sort,    "Bubble sort",    'f'); break;
            case 4: task_sort(bubble_sort,    "Bubble sort",    't'); break;
            case 5: task_sort(insertion_sort, "Insertion sort", 'f'); break;
            case 6: task_sort(insertion_sort, "Insertion sort", 't'); break;
            case 7: task_sort(quick_sort,     "Quick sort",     'f'); break;
            case 8: task_sort(quick_sort,     "Quick sort",     't'); break;
            case 0: return 0;
        }
    }
}
