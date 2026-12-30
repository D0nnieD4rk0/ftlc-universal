#include <stdio.h>

#ifdef EXPECT_HOST
#if !__has_include(<sqlite3.h>)
#error missing Linux system headers
#endif
#include <sqlite3.h>
#if SQLITE_VERSION_NUMBER < 3000000
#error incorrect Linux header
#endif
#elif __has_include(<sqlite3.h>)
#error unexpected Linux system headers
#endif

int main(void) {
    return fflush(stdout) != 0;
}
