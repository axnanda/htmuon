# winport — Windows / MinGW-w64 portability of `sol.cpp` (agent `winport`, branch `claude/cf2291a-winport`)

## Current status (top section is kept up to date; append-only log below)

*Work in progress — first checkpoint.*

Environment reproduced in this container (Ubuntu 24.04, 4 cores):

* `mingw-w64` cross compilers from the Ubuntu archive: `x86_64-w64-mingw32-g++-{posix,win32}` and
  `i686-w64-mingw32-g++-{posix,win32}`, all **GCC 13.2.0 / mingw-w64 11.0.1 (msvcrt)** — the same GCC and runtime
  version as Codeforces' "GNU G++20 13.2 (64 bit, winlibs)".
* `wine` 9.0, 64-bit and 32-bit (`wine32:i386`). **Wine in this container aborts with `free(): invalid pointer`
  while `TMPDIR` is set** (a Debian patch frees a `getenv` pointer) — always `unset TMPDIR` before calling wine.

Facts established so far (evidence in the log):

1. Baseline `sol.cpp` compiles with all four toolchains as C++17 / C++20 / C++23 (`-O2 -Wall -Wextra -static`):
   0 errors; only cosmetic warnings (`unused parameter argc/argv`, `nearEnd set but not used`, one
   `misleading-indentation`).
2. Both samples run under wine with all four builds and score exactly as on Linux (14.0714859355 / 0.1836316438).
   stdout is text mode, so the output ends in `\r\n` — harmless (whitespace-separated integers).

## Log

### 2026-12-10 — setup
* `apt-get install mingw-w64 g++-mingw-w64-{x86-64,i686}-{posix,win32} wine64 wine wine32:i386` works here
  (package registries reachable). GitHub releases (winlibs), repo.msys2.org and codeforces.com are **not** reachable.
* 12/12 builds (4 toolchains × 3 standards) OK, samples OK under wine (see top section).
