#define _GNU_SOURCE
#include <errno.h>
#include <execinfo.h>
#include <fcntl.h>
#include <linux/audit.h>
#include <linux/filter.h>
#include <linux/seccomp.h>
#include <signal.h>
#include <stddef.h>
#include <sys/prctl.h>
#include <sys/ptrace.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

_Static_assert(sizeof(struct statx) == 256 && offsetof(struct statx, stx_mtime) == 112 && offsetof(struct statx, stx_mnt_id) == 144, "statx");
_Static_assert(sizeof(struct sock_filter) == 8 && sizeof(struct sock_fprog) == 16 && sizeof(struct seccomp_data) == 64, "seccomp");
_Static_assert(sizeof(struct seccomp_notif) == 80 && sizeof(struct seccomp_notif_resp) == 24, "seccomp notify");

int main(void) {
    struct statx sx;
    struct stat st;
    CHECK(statx(AT_FDCWD, "/", AT_STATX_SYNC_AS_STAT, STATX_BASIC_STATS, &sx) == 0 && stat("/", &st) == 0);
    CHECK(sx.stx_ino == st.st_ino && sx.stx_mode == st.st_mode && sx.stx_mtime.tv_sec == st.st_mtime);
    CHECK(statx(AT_FDCWD, "/no such file", 0, STATX_ALL, &sx) == -1 && errno == ENOENT);

    CHECK(prctl(PR_CAPBSET_READ, 0) >= 0);
    struct sock_filter code[] = {BPF_STMT(BPF_LD | BPF_W | BPF_ABS, offsetof(struct seccomp_data, arch)),
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, AUDIT_ARCH_X86_64, 0, 0), BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW)};
    struct sock_fprog prog = {sizeof code / sizeof *code, code};
    CHECK(prog.len == 3 && code[1].code == 0x15 && code[2].k == 0x7fff0000U);

    volatile long word = 0x1234567890;
    pid_t child = fork();
    CHECK(child >= 0);
    if (!child) {
        if (ptrace(PTRACE_TRACEME, 0, 0, 0)) _exit(1);
        raise(SIGSTOP);
        _exit(word == 42 ? 0 : 2);
    }
    int status;
    CHECK(waitpid(child, &status, 0) == child);
    if (WIFSTOPPED(status)) {
        CHECK(ptrace(PTRACE_PEEKDATA, child, &word, 0) == 0x1234567890);
        CHECK(ptrace(PTRACE_POKEDATA, child, &word, 42L) == 0);
        CHECK(ptrace(PTRACE_CONT, child, 0, 0) == 0);
        CHECK(waitpid(child, &status, 0) == child);
        CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 0);
    } else {
        CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 1);
    }

    void* frames[8];
    int n = backtrace(frames, 8);
    CHECK(n >= 0 && n <= 8);
    backtrace_symbols_fd(frames, n, STDERR_FILENO);
    return 0;
}
