#include <linux/fs.h>
#include <linux/seccomp.h>
#include <asm/unistd.h>
#include <sys/syscall.h>
#include <stdio.h>

_Static_assert(sizeof(struct fsxattr) == 28, "fsxattr size");
_Static_assert(sizeof(struct seccomp_data) == 64, "seccomp_data size");
#ifndef FS_IOC_GETFLAGS
#error FS_IOC_GETFLAGS is not defined
#endif
#if !defined(__NR_read) || __NR_read != 0
#error unexpected __NR_read
#endif
#if !defined(__NR_brk) || __NR_brk != 12
#error unexpected __NR_brk
#endif
#if !defined(__NR_exit_group) || __NR_exit_group != 231
#error unexpected __NR_exit_group
#endif

int main(void) { return 0; }
