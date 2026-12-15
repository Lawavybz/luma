#include <stdio.h>

void luma_print_num(long long value) { printf("%lld", value); }
void luma_print_newline(void) { putchar('\n'); }
void luma_read_num(long long *destination) {
    if (scanf("%lld", destination) != 1) {
        fputs("Luma runtime error: expected an integer input.\n", stderr);
        *destination = 0;
    }
}
