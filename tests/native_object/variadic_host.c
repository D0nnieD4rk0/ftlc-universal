#include <stdarg.h>
#include <stdint.h>

struct variadic_cmp {
    unsigned arg;
    int op;
    uint64_t a, b;
};

_Static_assert(sizeof(struct variadic_cmp) == 24, "comparison ABI");

int variadic_host_probe(int shape, ...) {
    va_list ap;
    va_start(ap, shape);
    int ok = 1;
    switch (shape) {
    case 0:
        break;
    case 1: {
        int a = va_arg(ap, int);
        int b = va_arg(ap, int);
        double d = va_arg(ap, double);
        int once = va_arg(ap, int);
        ok = a == -7 && b == 65000 && d == 2.5 && once == 67;
        break;
    }
    case 2:
        for (int i = 1; i <= 10; ++i) {
            int n = va_arg(ap, int);
            double d = va_arg(ap, double);
            if (n != 100 + i || d != i + 0.25) ok = 0;
        }
        break;
    case 3: {
        typedef int (*callback_type)(int, double);
        callback_type callback = va_arg(ap, callback_type);
        int n = va_arg(ap, int);
        double d = va_arg(ap, double);
        ok = n == 19 && d == 4.25 && callback && callback(n, d) == 71;
        break;
    }
    default:
        ok = 0;
        break;
    }
    va_end(ap);
    return ok;
}

int variadic_host_structs(const int *context, unsigned action, int syscall_nr, unsigned count, ...) {
    if (*context != 31 || action != 23 || syscall_nr != 41 || count != 2) return 0;
    va_list ap;
    va_start(ap, count);
    struct variadic_cmp first = va_arg(ap, struct variadic_cmp);
    struct variadic_cmp second = va_arg(ap, struct variadic_cmp);
    int n = va_arg(ap, int);
    double d = va_arg(ap, double);
    va_end(ap);
    return first.arg == 1 && first.op == 4 && first.a == UINT64_C(0x123456789abcdef0) && first.b == UINT64_C(0xfedcba9876543210) &&
           second.arg == 5 && second.op == 7 && second.a == UINT64_C(0x8877665544332211) && second.b == UINT64_C(0x1122334455667788) &&
           n == 59 && d == 0.75;
}
