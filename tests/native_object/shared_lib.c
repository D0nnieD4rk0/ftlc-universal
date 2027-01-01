#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef int (*op)(int);
typedef struct { double x, y; } point;
typedef struct { long a, b, c; } big;
static int twice(int x) { return 2 * x; }
static int thrice(int x) { return 3 * x; }
static const op table[] = { twice, thrice };
static op current = twice;
static __thread int calls = 7;
static __thread char scratch[4000];
int add(int a, int b) { return a + b; }
int run(op f, int x) { calls++; return f(x); }
op pick(int k) { return table[k]; }
op get(void) { return current; }
void set(op f) { current = f; }
int use(int x) { return current(x); }
int is_twice(op f) { return f == twice; }
int seen(void) { return calls; }
int *tls_address(void) { return &calls; }
char *fill(const char *s) { strcpy(scratch, s); return scratch; }
point flip(point p) { point r = { p.y, p.x }; return r; }
big grow(big b, int k) { b.a += k; b.b += k; b.c += k; return b; }
static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
void sort(int *v, int n) { qsort(v, n, sizeof *v, cmp); }
char *text(double d) { char *s = malloc(64); snprintf(s, 64, "%.3f|%Lf", d, (long double)d); return s; }
static void bye(void) { puts("lib atexit"); }
__attribute__((constructor)) static void hello(void) { puts("lib loaded"); atexit(bye); }
