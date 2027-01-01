#include <stdio.h>
#include <string.h>
#include <unistd.h>
void say(int i);
#ifdef HOST
int main(void) {
  FILE* out = tmpfile();
  if (!out || dup2(fileno(out), 1) != 1) return 1;
  printf("h1\n"), say(1), printf("h2\n"), say(2), fputs("h3\n", stdout);
  if (fflush(NULL)) return 2;
  char got[256];
  ssize_t n = pread(1, got, sizeof got - 1, 0);
  got[n > 0 ? n : 0] = 0;
  if (strcmp(got, "h1\nlib 1 x\nputs\ncd\n1\nh2\nlib 2 x\nputs\ncd\n2\nh3\n")) {
    fprintf(stderr, "host_stdio: got \"%s\"\n", got);
    return 3;
  }
  return 0;
}
#else
void say(int i) {
  printf("lib %d %s\n", i, "x");
  puts("puts");
  putchar('c');
  fputs("d\n", stdout);
  fprintf(stdout, "%d\n", i);
}
#ifdef PROG
int host_main(void);
int main(void) { return host_main(); }
#endif
#endif
