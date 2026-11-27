#define _USE_MATH_DEFINES
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <ctype.h>
#include <limits.h>

#define STR_MAX 1024

/* ---------- Safe input ---------- */

static void clear_input(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* Reads an int with scanf check; repeats the prompt on error.
   Accepted values: [min, max]. */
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
        clear_input(); /* drop the rest of the line */
        if (x < min || x > max) {
            printf("Error: the number must be between %d and %d.\n", min, max);
            continue;
        }
        return x;
    }
}

static double read_double(const char *prompt, double min, double max)
{
    double x;
    for (;;) {
        printf("%s", prompt);
        int r = scanf("%lf", &x);
        if (r == EOF) {
            printf("\nEnd of input. Exiting.\n");
            exit(1);
        }
        if (r != 1) {
            printf("Error: a real number is required.\n");
            clear_input();
            continue;
        }
        clear_input();
        if (x < min || x > max) {
            printf("Error: the number must be between %g and %g.\n", min, max);
            continue;
        }
        return x;
    }
}

/* Reads a whole line (with spaces) via scanf("%[^\n]") with a check. */
static void read_line(const char *prompt, char *buf, int size)
{
    char fmt[32];
    snprintf(fmt, sizeof fmt, "%%%d[^\n]", size - 1);
    for (;;) {
        printf("%s", prompt);
        int r = scanf(fmt, buf);
        if (r == EOF) {
            printf("\nEnd of input. Exiting.\n");
            exit(1);
        }
        clear_input();
        if (r != 1 || buf[0] == '\0') {
            printf("Error: empty string, try again.\n");
            continue;
        }
        return;
    }
}

/* Array input: length first, then each element separately.
   The caller must free the memory. */
static int *read_array(int *n_out)
{
    int n = read_int("Enter array length (1..100000): ", 1, 100000);
    int *a = (int *)malloc((size_t)n * sizeof(int));
    if (a == NULL) {
        printf("Memory allocation error.\n");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        char prompt[64];
        snprintf(prompt, sizeof prompt, "A[%d] = ", i);
        a[i] = read_int(prompt, INT_MIN, INT_MAX);
    }
    *n_out = n;
    return a;
}

/* ---------- Task 1 ---------- */

static double f(double x)
{
    return 1.0 / (1.0 + x * x);
}

static double trapezoid_pi(long n)
{
    double h = 1.0 / (double)n;
    double sum = 0.0;
    for (long i = 1; i < n; i++)
        sum += f(h * (double)i);
    return 2.0 * h * (f(0.0) + f(1.0) + 2.0 * sum);
}

static void task1(void)
{
    double eps = read_double("Enter precision (e.g. 0.0001): ", 1e-12, 1.0);
    long n = 1;
    const long N_MAX = 1L << 28;
    double pi = trapezoid_pi(n);

    while (fabs(pi - M_PI) >= eps && n < N_MAX) {
        n *= 2;
        pi = trapezoid_pi(n);
    }

    printf("Number of intervals n = %ld, step h = %.3e\n", n, 1.0 / (double)n);
    printf("Approximate value : %.12f\n", pi);
    printf("M_PI              : %.12f\n", M_PI);
    printf("Difference        : %.3e\n", fabs(pi - M_PI));
    if (fabs(pi - M_PI) >= eps)
        printf("The requested precision was not reached (limit on n).\n");
}

/* ---------- Task 2 ---------- */

static void task2(void)
{
    int n;
    int *a = read_array(&n);
    int found = 0;

    printf("Local maxima: ");
    for (int i = 1; i < n - 1; i++) {
        if (a[i] > a[i - 1] && a[i] > a[i + 1]) {
            printf("%d ", a[i]);
            found = 1;
        }
    }
    if (!found)
        printf("none");
    printf("\n");
    free(a);
}

/* ---------- Task 3 ---------- */

static void task3(void)
{
    int n;
    int *a = read_array(&n);

    int best_start = 0, best_len = 1;
    int start = 0, len = 1;

    for (int i = 1; i < n; i++) {
        if (a[i] > a[i - 1]) {
            len++;
        } else {
            start = i;
            len = 1;
        }
        if (len > best_len) { /* strictly greater -> the first one is kept */
            best_len = len;
            best_start = start;
        }
    }

    printf("Longest strictly increasing sequence (length %d): ", best_len);
    for (int i = best_start; i < best_start + best_len; i++)
        printf("%d ", a[i]);
    printf("\n");
    free(a);
}

/* ---------- Task 4 ---------- */

static int reverse_number(int x)
{
    int r = 0;
    while (x > 0) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return r;
}

static void print_array(const int *a, int n)
{
    for (int i = 0; i < n; i++)
        printf("%d%c", a[i], (i % 10 == 9 || i == n - 1) ? '\n' : ' ');
}

static void task4(void)
{
    int a[30];
    for (int i = 0; i < 30; i++)
        a[i] = 10 + rand() % 99990; /* 10..99999 */

    printf("Original array:\n");
    print_array(a, 30);

    for (int i = 0; i < 30; i++)
        a[i] = reverse_number(a[i]);

    printf("Array after reversing the numbers:\n");
    print_array(a, 30);
}

/* ---------- Task 5 ---------- */

static char shift_letter(char c, int shift)
{
    if (c >= 'A' && c <= 'Z')
        return (char)('A' + ((c - 'A') + shift + 26) % 26);
    if (c >= 'a' && c <= 'z')
        return (char)('a' + ((c - 'a') + shift + 26) % 26);
    return c; /* digits and other characters are not encrypted */
}

static void task5(void)
{
    char s[STR_MAX];
    read_line("Enter a string: ", s, STR_MAX);

    unsigned char first = (unsigned char)s[0];

    if ((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z')) {
        int key = 1 + rand() % 9;
        for (size_t i = 0; s[i] != '\0'; i++)
            s[i] = shift_letter(s[i], key);
        printf("Encrypted string: %s\n", s);
        printf("Key: %d\n", key);
    } else if (isdigit(first)) {
        int key = s[0] - '0';
        for (size_t i = 0; s[i] != '\0'; i++)
            s[i] = shift_letter(s[i], -key);
        printf("Decrypted string: %s\n", s);
    } else {
        printf("The string must start with a letter or a digit.\n");
    }
}

/* ---------- Task 6 ---------- */

/* Length of the word starting at position p (up to a space or end of string). */
static int word_len(const char *p)
{
    int len = 0;
    while (p[len] != '\0' && p[len] != ' ')
        len++;
    return len;
}

static void task6(void)
{
    char s[STR_MAX];
    read_line("Enter a string (words separated by spaces): ", s, STR_MAX);

    int prev = 0; /* length printed on the previous pass */
    for (;;) {
        /* find the minimal word length greater than prev */
        int min = 0;
        for (const char *p = s; *p != '\0';) {
            if (*p == ' ') { p++; continue; }
            int len = word_len(p);
            if (len > prev && (min == 0 || len < min))
                min = len;
            p += len;
        }
        if (min == 0)
            break;

        /* print all words of length min in their original order */
        for (const char *p = s; *p != '\0';) {
            if (*p == ' ') { p++; continue; }
            int len = word_len(p);
            if (len == min)
                printf("%.*s\n", len, p);
            p += len;
        }
        prev = min;
    }
}

/* ---------- main ---------- */

int main(void)
{
    srand((unsigned)time(NULL));

    for (;;) {
        printf("\n==============================\n");
        printf("Lab work No. 3, variant 1\n");
        printf("Student: Last name First name, group XXXX\n"); /* <-- put your data here */
        printf("==============================\n");
        printf("1. Compute pi (trapezoid method)\n");
        printf("2. Local maxima of an array\n");
        printf("3. Longest increasing sequence\n");
        printf("4. Array of 30 numbers and digit reversal\n");
        printf("5. Caesar cipher\n");
        printf("6. Words in ascending order of length\n");
        printf("0. Exit\n");

        int choice = read_int("Choose a menu item: ", 0, 6);
        printf("\n");

        switch (choice) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case 4: task4(); break;
            case 5: task5(); break;
            case 6: task6(); break;
            case 0: return 0;
        }
    }
}