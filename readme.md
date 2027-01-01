# FTLC Universal

**Compile C and C++ with FTLC, then link against the Linux libraries you already use.**

[Upstream FTLC](https://github.com/rysana-os/ftlc) compiles directly to machine code and ships its own runtime and standard library. Universal keeps that standalone workflow and adds a second one on x86-64 Linux: emit a native ELF object, then use your system linker to turn it into a program that uses existing libraries, or into a shared library of your own.

The current version is based on upstream FTLC 0.6.1.

The release binary is called **`ftlc`**. It runs without AVX2 or BMI2. By default, generated code targets the CPU you compile on. Use `-march=x86-64` when the result needs to run on other x86-64 machines.

## What Universal adds

| Feature | What you can do |
| --- | --- |
| Native objects | Link an FTLC program with prebuilt `.a` and `.so` libraries using `cc -no-pie`. |
| Shared libraries | Build a `.so` from C or C++ with `--native-object -shared`. It needs no extra runtime library. |
| C interoperability | Call external functions, `printf`-style ones included, pass structs by value, access imported variables and pass callbacks in both directions. |
| One process, shared state | The heap, environment, `errno`, standard streams and signal handlers are shared with the system's C library. |
| System headers | Headers in `/usr/include` are found automatically, behind the ones FTLC bundles. |
| Host threads | Keep `__thread`, `_Thread_local` and C++ `thread_local` state separate even when a library creates the worker thread. |
| Native build cache | Use `--cache` to reuse unchanged objects and eligible compiled functions. `--cache=stats` reports hits; `--cache=off` disables reuse. |

We've used this path to compile Goose-generated C and its runtime together for an SDL desktop application, to build that application's C libraries, to compile a terminal application that uses curl, ncurses, SQLite and LuaJIT, and to link a C++ dictation utility against a Rust static library, Wayland and json-c.

## Install on x86-64 Linux

Download `ftlc-universal-linux-x64.tar.gz` and its `.sha256` file from [Releases](https://github.com/D0nnieD4rk0/ftlc-universal/releases/latest). In a fresh directory containing both files:

```sh
sha256sum -c ftlc-universal-linux-x64.tar.gz.sha256
tar -xzf ftlc-universal-linux-x64.tar.gz
./ftlc --version
```

To install for your user, put `ftlc` in a directory on your `PATH`. If you already have `~/.local/bin/ftlc`, move it aside first.

```sh
mkdir -p ~/.local/bin
install -m 755 ftlc ~/.local/bin/ftlc
```

Use this fork's releases for updates. **Do not use `ftlc upgrade`**: it fetches upstream binaries, which lack Universal's changes. `ftlc install` also downloads upstream's tools, which we don't build or test.

## Try it with zlib

Save this as `version.c`. You need the system C linker and the zlib development library for the final link.

```c
#include <stdio.h>

extern const char *zlibVersion(void);

int main(void) {
    puts(zlibVersion());
    return 0;
}
```

```sh
ftlc --native-object --cache -O2 version.c -o version.o
cc -no-pie version.o -lz -o version
./version
```

FTLC compiles the program. `cc` links the object with zlib; it does not recompile your source. For a standalone program that uses only FTLC's own libraries, use `ftlc -O2 hello.c -o hello` instead.

## Build a shared library

Save this as `greet.c`:

```c
#include <stdio.h>

void greet(const char *name) {
    printf("Hello, %s\n", name);
}
```

```sh
ftlc --native-object -shared -O2 greet.c -o greet.o
cc -shared greet.o -o libgreet.so
```

Every C function and variable that isn't `static` is exported, as with `cc`. Visibility attributes, `#pragma GCC visibility` and `-fvisibility=hidden` are respected, and `-Wl,--export=NAME` exports only what you name. In C++, declare what you export `extern "C"`.

Use the library from any program, or load it with `dlopen`:

```c
void greet(const char *name);

int main(void) {
    greet("world");
    return 0;
}
```

```sh
cc main.c -L. -lgreet -Wl,-rpath,. -o hello
./hello
```

To load existing libraries from an otherwise standalone FTLC program, upstream's `-fdlopen` is there too: see [shared libraries](docs/shared-libraries.md). That page describes upstream FTLC, which does not build them.

## Where native mode has limits

- `--native-object` takes the **whole program or library** in one command. Pass all its source files together. It is not a drop-in replacement for `cc -c`.
- FTLC code has its own C library beside the system's, and some things cannot pass between FTLC code and host libraries: mutexes, condition variables and semaphores, `va_list`, `jmp_buf`, and any `FILE*` other than `stdin`, `stdout` and `stderr`. **Most of these fail without a clear message.**
- C++ exceptions cannot cross that boundary, and there is no general C++ ABI interoperability: use `extern "C"`.
- Functions with variable arguments can be called, but not exported or passed as callbacks. Exported thread-local variables, `ifunc` and the linker's `--wrap` are not supported.
- Link programs with `-no-pie`. Programs using native callback slots need an executable mapping at `0x10000`; restrictive host policies can prevent startup. Shared libraries do not need it.
- Native mode needs glibc. Your linked executable still needs any shared libraries you chose, and the compiler's baseline CPU support does not change what those libraries require.

## Branches and verification

| Branch | Purpose |
| --- | --- |
| `master` | FTLC Universal releases, installed as `ftlc` |
| [dev](https://github.com/D0nnieD4rk0/ftlc-universal/tree/dev) | Experimental builds, installed separately as `ftlc-dev` |
| [compat](https://github.com/D0nnieD4rk0/ftlc-universal/tree/compat) | Original CPU compatibility line without native-object extensions. [0.5.0 compatibility release](https://github.com/D0nnieD4rk0/ftlc-universal/releases/tag/ftlc-universal-0.5.0-1) |

[Our build workflow](.github/workflows/compatibility.yml) bootstraps with GCC 14, compares two successive FTLC self-builds byte for byte, and runs C, C++, native linking, shared library, callback, thread and cache tests under a restricted Ivy Bridge CPU model. For the Universal build flags, follow the workflow; [upstream build instructions](docs/build.md) describe the original compiler.

## Credits and license

FTLC Universal is an independent, unofficial fork. FTLC and its logo are trademarks of Rysana, Inc. This project is not affiliated with or endorsed by Rysana, Inc.

The original compiler is by the [FTLC developers](https://github.com/rysana-os/ftlc). Native ELF and interoperability work builds on [Derpedyea/h2cc](https://github.com/Derpedyea/h2cc) and [fwsGonzo/ftlc](https://github.com/fwsGonzo/ftlc).

[MIT with a runtime exception](LICENSE). Some math routines from LLVM and Arm use the [Apache 2.0 license with LLVM exceptions](docs/apache-2.0.txt).
