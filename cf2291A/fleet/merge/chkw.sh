#!/bin/bash
# chkw.sh FILE.cpp : (from fleet/spd) compile with MinGW and report ymm<->stack moves that require 32-byte alignment
T=$(mktemp /tmp/claude-0/s/402134539828/scratchpad/chkw.XXXX.s)
x86_64-w64-mingw32-g++ -O2 -std=c++20 -S -o $T "$1" || exit 1
awk '/\.seh_proc/{fn=$2} /ymm/ && /\((%rsp|%rbp)/ && !/vbroadcast/ {print fn": "$0}' $T | head -5
echo "aligned-ymm-stack-ops: $(awk '/ymm/ && /\((%rsp|%rbp)/ && /vmova|vmovdqa/' $T | wc -l)  any-ymm-stack-ops(non-broadcast): $(awk '/ymm/ && /\((%rsp|%rbp)/ && !/vbroadcast/' $T | wc -l)"
