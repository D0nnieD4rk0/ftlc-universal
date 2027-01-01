#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
int swap_action(void);
int swap_signal(void (*host)(int));
#ifdef HOST
static volatile sig_atomic_t infos, plains;
static void on_info(int sig, siginfo_t* info, void* context) { infos += info->si_signo == sig && context; }
static void on_plain(int sig) { plains++; }
int main(void) {
  struct sigaction mine = {0}, now;
  mine.sa_sigaction = on_info;
  mine.sa_flags = SA_SIGINFO | SA_RESTART;
  if (sigaction(SIGUSR1, &mine, 0) || swap_action()) return 1;
  raise(SIGUSR1);
  if (infos != 1 || sigaction(SIGUSR1, 0, &now)) return 2;
  if (now.sa_sigaction != on_info || !(now.sa_flags & SA_SIGINFO) || !(now.sa_flags & SA_RESTART)) return 3;
  if (signal(SIGUSR2, on_plain) == SIG_ERR || swap_signal(on_plain)) return 4;
  raise(SIGUSR2);
  return plains == 1 ? 0 : 5;
}
#else
static volatile sig_atomic_t caught;
static void own(int sig) { caught++; }
int swap_action(void) {
  struct sigaction mine = {0}, old, now;
  mine.sa_handler = own;
  if (sigaction(SIGUSR1, &mine, &old) || !(old.sa_flags & SA_SIGINFO) || !old.sa_sigaction) return 1;
  raise(SIGUSR1);
  if (caught != 1 || sigaction(SIGUSR1, &old, 0) || sigaction(SIGUSR1, 0, &now)) return 2;
  return now.sa_sigaction == old.sa_sigaction ? 0 : 3;
}
int swap_signal(void (*host)(int)) {
  if (signal(SIGUSR2, own) != host) return 1;
  raise(SIGUSR2);
  if (caught != 2) return 2;
  return signal(SIGUSR2, host) == own ? 0 : 3;
}
#ifdef PROG
int host_main(void);
int main(void) { return host_main(); }
#endif
#endif
