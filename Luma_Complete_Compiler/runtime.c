#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void luma_print_num(long long value) { printf("%lld", value); }
void luma_print_text(const char *value) { fputs(value ? value : "", stdout); }
void luma_print_newline(void) { putchar('\n'); }
char *luma_concat(const char *left, const char *right) {
    size_t left_size = strlen(left ? left : "");
    size_t right_size = strlen(right ? right : "");
    char *result = (char *)malloc(left_size + right_size + 1);
    if (result == NULL) {
        fputs("Luma runtime error: out of memory.\n", stderr);
        exit(EXIT_FAILURE);
    }
    memcpy(result, left ? left : "", left_size);
    memcpy(result + left_size, right ? right : "", right_size);
    result[left_size + right_size] = '\0';
    return result;
}
void luma_read_num(long long *destination) {
    if (scanf("%lld", destination) != 1) {
        fputs("Luma runtime error: expected an integer input.\n", stderr);
        *destination = 0;
    }
}
