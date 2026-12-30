#include <stdarg.h>
#include <stdint.h>

struct variadic_cmp {
    unsigned arg;
    int op;
    uint64_t a, b;
};

_Static_assert(sizeof(struct variadic_cmp) == 24, "comparison ABI");

int variadic_host_probe(int shape, ...);
int variadic_host_structs(const int *context, unsigned action, int syscall_nr, unsigned count, ...);

static volatile int evaluations;
static int evaluated(void) {
    ++evaluations;
    return 67;
}

static volatile int callback_hits;
static int callback(int n, double d) {
    ++callback_hits;
    return n == 19 && d == 4.25 ? 71 : 0;
}

__attribute__((noinline)) static int internal_probe(int expected, ...) {
    va_list ap;
    va_start(ap, expected);
    int n = va_arg(ap, int);
    double d = va_arg(ap, double);
    va_end(ap);
    return n == expected && d == -1.5;
}

int main(void) {
    if (!variadic_host_probe(1, (signed char)-7, (unsigned short)65000, (float)2.5, evaluated()) || evaluations != 1)
        return 1;
    if (!variadic_host_probe(2, 101, 1.25, 102, 2.25, 103, 3.25, 104, 4.25, 105, 5.25,
                             106, 6.25, 107, 7.25, 108, 8.25, 109, 9.25, 110, 10.25))
        return 2;
    if (!variadic_host_probe(0)) return 3;
    if (!variadic_host_probe(3, callback, 19, 4.25) || callback_hits != 1) return 4;

    int context = 31;
    struct variadic_cmp first = {1, 4, UINT64_C(0x123456789abcdef0), UINT64_C(0xfedcba9876543210)};
    struct variadic_cmp second = {5, 7, UINT64_C(0x8877665544332211), UINT64_C(0x1122334455667788)};
    if (!variadic_host_structs(&context, 23, 41, 2, first, second, 59, 0.75)) return 5;
    if (!internal_probe(12, (short)12, (float)-1.5)) return 6;
    return 0;
}
