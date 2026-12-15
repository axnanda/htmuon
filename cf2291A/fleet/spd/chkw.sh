#!/bin/bash
# usage: chkw.sh FILE.cpp : compile with MinGW and report any ymm<->stack moves that require 32-byte alignment
x86_64-w64-mingw32-g++ -O2 -std=c++20 -S -o /tmp/claude-0/s/171399615621/scratchpad/chkw.s "$1" || exit 1
awk '/\.seh_proc/{fn=$2} /ymm/ && /\((%rsp|%rbp)/ && !/vbroadcast/ {print fn": "$0}' /tmp/claude-0/s/171399615621/scratchpad/chkw.s | head -20
echo "aligned-ymm-stack-ops: $(awk '/ymm/ && /\((%rsp|%rbp)/ && /vmova|vmovdqa/' /tmp/claude-0/s/171399615621/scratchpad/chkw.s | wc -l)  any-ymm-stack-ops(non-broadcast): $(awk '/ymm/ && /\((%rsp|%rbp)/ && !/vbroadcast/' /tmp/claude-0/s/171399615621/scratchpad/chkw.s | wc -l)"
