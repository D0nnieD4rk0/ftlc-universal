#include <errno.h>
#include <ifaddrs.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

static volatile sig_atomic_t hits;
static void count(int sig) { hits += sig == SIGPIPE; }

int main(void) {
    struct sigaction act, old;
    memset(&act, 0, sizeof act);
    act.sa_handler = SIG_IGN;
    if (sigaction(SIGPIPE, &act, 0) || raise(SIGPIPE)) return 1;
    if (sigaction(SIGPIPE, 0, &old) || old.sa_handler != SIG_IGN) return 2;
    int ends[2];
    if (pipe(ends) || close(ends[0]) || write(ends[1], "x", 1) != -1 || errno != EPIPE) return 3;
    if (signal(SIGPIPE, count) != SIG_IGN || raise(SIGPIPE) || hits != 1) return 4;
    if (signal(SIGPIPE, SIG_DFL) != count) return 5;
    if (sigaction(SIGPIPE, 0, &old) || old.sa_handler != SIG_DFL) return 6;

    struct ifaddrs *all = 0;
    int loopback = 0;
    if (getifaddrs(&all)) return 7;
    for (struct ifaddrs *i = all; i; i = i->ifa_next) loopback |= !strcmp(i->ifa_name, "lo");
    freeifaddrs(all);
    return loopback ? 0 : 8;
}
