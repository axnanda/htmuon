#!/bin/bash
# 4th core: sparse trap study first (coordinator priority), then the N=319 bound / N-scaling plan (core4.sh, no wait)
cd "$(dirname "$0")"; ./trapstudy.sh > trapstudy.log 2>&1; ./core4.sh nowait > core4.log 2>&1
