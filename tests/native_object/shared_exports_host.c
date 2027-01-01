#include <stdio.h>
typedef struct { const char *name; int version; int (*run)(int); } plugin;
extern const plugin descriptor; extern plugin writable; extern int shown, zeroed[4]; int api_fn(void); int plain_fn(void);
int other(int); int pub(void); extern int same_data;
int main(void) { if (other(1) != 2 || pub() != 3 || same_data != 5) return 2; shown = 50; zeroed[2] = 1000; writable.version = 9; int a = api_fn(); printf("%s %d %d %d %d\n", descriptor.name, descriptor.version, descriptor.run(1), a, plain_fn()); return a != 13 + 50 + 1000 + 9; }
