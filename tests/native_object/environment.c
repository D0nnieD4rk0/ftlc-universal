#include <dlfcn.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/auxv.h>
extern char **environ;
int check(void) {
  int bad = 0;
  char *(*host_get)(const char *) = (char *(*)(const char *))dlsym(RTLD_DEFAULT, "getenv");
  int (*host_set)(const char *, const char *, int) = (int (*)(const char *, const char *, int))dlsym(RTLD_DEFAULT, "setenv");
  setenv("FTLC_ENV_A", "one", 1); if (!host_get("FTLC_ENV_A") || strcmp(host_get("FTLC_ENV_A"), "one")) bad |= 1;
  for (int k = 0; k < 50; k++) { char n[32]; snprintf(n, 32, "FTLC_ENV_H%d", k); host_set(n, "two", 1); if (!getenv(n)) bad |= 2; snprintf(n, 32, "FTLC_ENV_F%d", k); setenv(n, "3", 1); if (!host_get(n)) bad |= 4; }
  unsetenv("FTLC_ENV_A"); if (host_get("FTLC_ENV_A")) bad |= 8;
  int n = 0; for (char **e = environ; *e; e++) n += !strncmp(*e, "FTLC_ENV_", 9); if (n != 100) bad |= 16;
  if (sysconf(_SC_PAGESIZE) != 4096 || getauxval(AT_PAGESZ) != 4096) bad |= 32;
  if (system("test \"$FTLC_ENV_H7\" = two")) bad |= 64;
  int *(*host_errno)(void) = (int *(*)(void))dlsym(RTLD_DEFAULT, "__errno_location");
  long (*host_strtol)(const char *, char **, int) = (long (*)(const char *, char **, int))dlsym(RTLD_DEFAULT, "strtol");
  errno = ENOENT; if (*host_errno() != ENOENT) bad |= 128;
  errno = 0; host_strtol("99999999999999999999999", 0, 10); if (errno != ERANGE) bad |= 256;
  return bad;
}
#ifdef PROG
int main(void) { int b = check(); printf("env %d\n", b); return b; }
#endif
