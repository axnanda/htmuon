#!/bin/bash
# 4th core: sparse trap study first (coordinator priority), then the N=319 bound / N-scaling plan (core4.sh)
cd "$(dirname "$0")"; ./trapstudy.sh wait > trapstudy.log 2>&1; ./core4.sh > core4.log 2>&1
