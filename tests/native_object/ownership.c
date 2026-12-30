#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdint.h>

extern void *foreign_new(size_t);
extern int foreign_check(void *, size_t);
extern int foreign_streams(FILE *, FILE *, FILE *);

int main(void) {
    unsigned char *p = foreign_new(119);
    if (!p || malloc_usable_size(p) < 119) return 1;
    p = realloc(p, 7000);
    if (!p || p[118] != 33) return 2;
    free(p);
    if (!foreign_check(calloc(31, 8), 248)) return 3;
    void *q = aligned_alloc(128, 256);
    if (!q || ((uintptr_t)q % 128)) return 4;
    memset(q, 0, 256);
    if (!foreign_check(q, 256)) return 5;
    if (!foreign_streams(stdin, stdout, stderr)) return 7;
    if (fileno(stdin) != 0 || fileno(stdout) != 1 || fileno(stderr) != 2) return 8;
    return 0;
}
