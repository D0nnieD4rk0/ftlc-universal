#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

static int run(int fd, int close_first, int expected) {
    posix_spawn_file_actions_t actions;
    if (posix_spawn_file_actions_init(&actions)) return 1;
    int rc = posix_spawn_file_actions_adddup2(&actions, fd, 42);
    if (!rc && close_first) rc = posix_spawn_file_actions_addclose(&actions, 42);
    if (!rc) rc = posix_spawn_file_actions_addfchdir_np(&actions, 42);
    if (!rc) rc = posix_spawn_file_actions_addclosefrom_np(&actions, 3);
    if (rc) {
        posix_spawn_file_actions_destroy(&actions);
        return 1;
    }
    pid_t child;
    char *args[] = {"test", "-f", "only-in-child", NULL};
    char *env[] = {NULL};
    rc = posix_spawn(&child, "/usr/bin/test", &actions, NULL, args, env);
    posix_spawn_file_actions_destroy(&actions);
    if (rc) return rc != expected;
    int status;
    return waitpid(child, &status, 0) != child || status != 0 || expected != 0;
}

int main(void) {
    int dir = open("child", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    int file = open("child/only-in-child", O_RDONLY);
    if (dir < 0 || file < 0) return 1;
    if (run(dir, 0, 0)) return 2;
    if (run(dir, 1, EBADF)) return 3;
    if (run(file, 0, ENOTDIR)) return 4;
    if (access("child/only-in-child", F_OK)) return 5;
    return close(dir) || close(file);
}
