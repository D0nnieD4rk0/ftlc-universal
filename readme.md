# FTLC Universal — compatibility branch

This branch keeps the original CPU compatibility changes without Universal’s native-object extensions.
For the full compiler, see [FTLC Universal on master](https://github.com/D0nnieD4rk0/ftlc-universal).

FTLC is a fast C23 and C++23 compiler with its own runtime and library.

This fork extends hardware compatibility to older x86-64 processors, including those without AVX2 and BMI2.
The compiler automatically targets the capabilities of the host CPU, allowing modern hardware to retain its
advantages without leaving older hardware behind.

- Tested against GCC and Clang on tens of millions of programs and real-world projects by the upstream developers.
- Zero dependencies; static executables for x86-64 Linux (best support), arm64 Linux, macOS,
  Windows and WebAssembly (WASI).
- Optimizes by default and compiles on all cores, direct to machine code.
- Clear diagnostics with auto-fixes, built-in lints, and JSON form for tools.
- Make it your own: [plugins](docs/plugins.md) run your code inside the compiler, at native speed. A query, a
  grammar, a schema or a script becomes checked C++ before the optimizer sees it, so it costs nothing at run time.

## Install

Download the [0.5.0 compatibility build](https://github.com/D0nnieD4rk0/ftlc-universal/releases/tag/ftlc-universal-0.5.0-1).
This branch contains the 0.5.3 sources; the published compatibility binary is still 0.5.0.

```sh
tar -xzf ftlc-universal-linux-x64.tar.gz
mkdir -p ~/.local/bin
install -m 755 ftlc ~/.local/bin/ftlc-compat
```

Prebuilt compatibility binaries are currently available for x86-64 Linux. Tested on Intel Ivy Bridge.

Explicit architecture selection through `-march` remains supported.

For other platforms, see the [upstream project](https://github.com/rysana-os/ftlc) or [build from source](docs/build.md).

## More

- Docs: [start here](docs/start-here.md)
- Upstream: [rysana-os/ftlc](https://github.com/rysana-os/ftlc)
- News: [rysana.com/ftlc/news](https://rysana.com/ftlc/news)

## License

MIT, with a runtime exception: programs you compile with FTLC are yours. A few math routines are from LLVM and
Arm, under Apache 2.0 with LLVM exceptions ([LICENSE](LICENSE)).

FTLC and its logo are trademarks of Rysana, Inc.

FTLC Universal is an independent, unofficial fork. It is not affiliated with or endorsed by Rysana, Inc.
All credit for the original compiler goes to its upstream developers.
