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

### 2026-12-10 — checkpoint at fleet spin-down (charter NOT finished; no patch, no test script, no measurements yet)
* **Compiler option (preliminary, reasoned — performance was not measured):** pick a 64-bit option, preferably "GNU G++20 13.2 (64 bit, winlibs)" — the only configuration close to what was actually built and run here (GCC 13.2.0 + mingw-w64 11.0.1). Avoid 32-bit "G++17 7.3.0" (64-bit multiplies in the scan loops, x87 math, old runtime).
* **Tested:** 12/12 cross builds (GCC 13.2 posix/win32 × x86_64/i686 × C++17/20/23) with 0 errors; both samples correct under wine with all four builds, exit after ≈4.64–4.70 s wall. Nothing else was run (no stress, no big instances, no timing).
* **Timer (read from headers/sources, not measured):** posix-thread libstdc++ defines `_GLIBCXX_USE_CLOCK_MONOTONIC` → winpthreads `clock_gettime(CLOCK_MONOTONIC)` = `QueryPerformanceFrequency`+`QueryPerformanceCounter` per call (same code in mingw-w64 v5.0.3 / v11.0.1 / v12.0.0) — fine. win32-thread libstdc++ does **not** define it, so `steady_clock` presumably falls back to the system clock (`gettimeofday`: precise on v11+/Win8+, coarse `GetSystemTimeAsFileTime` on v5.0.3, not monotonic). Proposed but **not written/tested**: `QueryPerformanceCounter` under `#ifdef _WIN32`, declared by hand (no `<windows.h>`, its `min/max/near/far/small` macros are a hazard).
* **stdin (reasoned only, no experiment):** `fread`-until-short-read should be correct in text mode; `\r` is skipped as whitespace by the parser; input contains no 0x1A. `_setmode(_fileno(stdin), _O_BINARY)` was not evaluated.
* **No portability defect found in `sol.cpp` so far** (it compiles and runs); `long`/`%lld`/POSIX headers are not used. 32-bit vs 64-bit speed, safe `TL`, stack/memory, AVX2 review of `simd`: not started.
* Could not exercise the real judge toolchains: winlibs / MSYS2 hosts are blocked; the genuine MinGW 7.3.0 i686 archive (SourceForge) was downloaded but running its `g++.exe` under wine was denied by the session's permission classifier — untested.
