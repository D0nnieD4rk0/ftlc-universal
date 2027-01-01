#include <stdio.h>
typedef struct { const char *name; int version; int (*run)(int); } plugin;
extern const plugin descriptor; extern plugin writable; extern int shown, zeroed[4]; int api_fn(void); int plain_fn(void);
int main(void) { shown = 50; zeroed[2] = 1000; writable.version = 9; int a = api_fn(); printf("%s %d %d %d %d\n", descriptor.name, descriptor.version, descriptor.run(1), a, plain_fn()); return a != 13 + 50 + 1000 + 9; }
