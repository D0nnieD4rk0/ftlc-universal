#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef int (*op)(int);
#define CHECK(c) do { if (!(c)) { printf("FAILED line %d: %s\n", __LINE__, #c); bad++; } } while (0)
static int half(int x) { return x / 2; }
static void *get(void *l, const char *n) { void *p = dlsym(l, n); if (!p) { printf("missing %s\n", n); exit(1); } return p; }
static op again_nested; static void *cxx;
static int reenter(int x) { int (*nested)(op, int) = (int (*)(op, int))get(cxx, "nested"); return nested(half, -x) + nested(half, x); }
static void *host_thread(void *p) { const char *(*t)(const char *) = (const char *(*)(const char *))p; return strcmp(t("!"), "fresh!") ? (void *)1 : 0; }
int main(int argc, char **argv) {
  int bad = 0, seen = 0;
  void *a = dlopen(argv[1], RTLD_NOW), *b = dlopen(argv[2], RTLD_NOW); cxx = b;
  if (!a || !b) return puts(dlerror()), 1;
  op (*pick)(int) = (op (*)(int))get(a, "pick"); int (*run)(op, int) = (int (*)(op, int))get(a, "run"); int (*use)(int) = (int (*)(int))get(a, "use"); void (*set)(op) = (void (*)(op))get(a, "set"); op (*geta)(void) = (op (*)(void))get(a, "get");
  op (*nth)(int) = (op (*)(int))get(b, "nth"); int (*through)(op, int) = (int (*)(op, int))get(b, "through"); int (*nested)(op, int) = (int (*)(op, int))get(b, "nested");
  CHECK(((int (*)(const char *))get(b, "lookup"))("two") == 2); CHECK(((int (*)(const char *))get(b, "lookup"))("x") == -1);
  CHECK(((int (*)(int, int))get(b, "virt"))(6, 7) == 42);
  CHECK(through(half, 8) == 5 + 40); CHECK(through(pick(0), 8) == 17 + 160); CHECK(run(nth(0), 8) == 9); CHECK(run(nth(1), 8) == 80);
  CHECK(pick(0) != nth(0)); set(nth(1)); CHECK(use(3) == 30); CHECK(geta() == nth(1));
  CHECK(nested(half, -1) == 3); CHECK(nested(reenter, 10) == 3 + 5);
  int (*workers)(int) = (int (*)(int))get(b, "workers"); CHECK(workers(8) == 28 + 8 * 6);
  for (int k = 0; k < 20; k++) { pthread_t t; void *r; pthread_create(&t, 0, host_thread, get(b, "tls_text")); pthread_join(t, &r); CHECK(!r); }
  ((void (*)(int *))get(b, "watch"))(&seen); ((void (*)(const char *))get(b, "say"))("hello from c++");
  CHECK(!dlclose(b)); CHECK(seen == 1013);
  for (int k = 0; k < 30; k++) { void *l = dlopen(argv[2], RTLD_NOW); CHECK(l != 0); if (!l) { puts(dlerror()); break; } CHECK(((int (*)(int, int))get(l, "virt"))(k, 2) == 2 * k); dlclose(l); }
  CHECK(run(pick(1), 4) == 12);
  printf("multi %s\n", bad ? "BAD" : "ok"); fflush(stdout); return bad;
}
