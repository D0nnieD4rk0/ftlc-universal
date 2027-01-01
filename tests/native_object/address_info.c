#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
int probe(int x) { return x; }
int check(void) { Dl_info i = {0}, j = {0}; int a = dladdr((void *)probe, &i), b = dladdr(dlsym(RTLD_DEFAULT, "qsort"), &j); printf("%d %s | %d %s %s\n", a, i.dli_fname, b, j.dli_fname, j.dli_sname); return !(a && b && j.dli_sname && strstr(j.dli_fname, "libc")); }
#ifdef PROG
int main(void) { return check(); }
#endif
