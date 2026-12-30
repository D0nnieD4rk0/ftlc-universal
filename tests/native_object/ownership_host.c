#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void *foreign_new(size_t n) { void *p = malloc(n); return p ? memset(p, 33, n) : NULL; }
int foreign_check(void *p, size_t n) {
    if (!p) return 0;
    for (size_t i = 0; i < n; i++) if (((unsigned char *)p)[i]) return 0;
    void *q = realloc(p, 4000);
    free(q ? q : p);
    return q != NULL;
}
int foreign_streams(FILE *a, FILE *b, FILE *c) { return a == stdin && b == stdout && c == stderr; }
