#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef int (*op)(int);
typedef struct { double x, y; } point;
typedef struct { long a, b, c; } big;
static int neg(int x) { return -x; }
static void *lib;
#define F(ret, name, ...) ret (*name)(__VA_ARGS__) = (ret (*)(__VA_ARGS__))dlsym(lib, #name); if (!name) return printf("missing %s\n", #name), 1
#define CHECK(c) do { if (!(c)) { printf("FAILED line %d: %s\n", __LINE__, #c); bad++; } } while (0)
static void *worker(void *p) { int *(*a)(void) = p; int *q = a(); long ok = *q == 7; *q = 99; return (void *)ok; }
int main(int argc, char **argv) {
  int bad = 0;
  lib = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
  if (!lib) return puts(dlerror()), 1;
  F(int, add, int, int); F(int, run, op, int); F(op, pick, int); F(op, get, void); F(void, set, op); F(int, use, int);
  F(int, is_twice, op); F(int, seen, void); F(int *, tls_address, void); F(char *, fill, const char *); F(point, flip, point);
  F(big, grow, big, int); F(void, sort, int *, int); F(char *, text, double);
  CHECK(!dlsym(lib, "twice")); CHECK(!dlsym(lib, "malloc") || dlsym(lib, "malloc") == (void *)malloc); CHECK(!dlsym(lib, "main"));
  CHECK(add(2, 3) == 5); CHECK(run(neg, 4) == -4); CHECK(seen() == 8);
  CHECK(pick(0)(21) == 42); CHECK(pick(1)(5) == 15); CHECK(get() == pick(0)); CHECK(is_twice(pick(0))); CHECK(!is_twice(neg)); CHECK(!is_twice(pick(1)));
  set(neg); CHECK(use(3) == -3); CHECK(get() == neg); set(pick(1)); CHECK(use(3) == 9); CHECK(run(pick(1), 2) == 6);
  CHECK(!strcmp(fill("hi"), "hi"));
  point p = flip((point){1, 2}); CHECK(p.x == 2 && p.y == 1);
  big b = grow((big){1, 2, 3}, 10); CHECK(b.a == 11 && b.c == 13);
  int v[] = {3, 1, 2}; sort(v, 3); CHECK(v[0] == 1 && v[2] == 3);
  char *s = text(1.5); CHECK(!strcmp(s, "1.500|1.500000")); free(s);
  for (int k = 0; k < 20; k++) { pthread_t t; void *r; pthread_create(&t, 0, worker, (void *)tls_address); pthread_join(t, &r); CHECK(r == (void *)1); }
  CHECK(*tls_address() == 9);
  puts("closing"); fflush(stdout); CHECK(!dlclose(lib));
  printf("%s\n", bad ? "BAD" : "ok"); return bad;
}
