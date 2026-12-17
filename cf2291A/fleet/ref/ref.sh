#!/bin/bash
# ref.sh CAND.cpp [MODE]   -- see README.md.   MODE: (empty)=default 68 inst x 1 seed | quick | full | small | an integer = seeds
D=$(dirname "$(readlink -f "$0")"); exec python3 "$D/ref.py" "$@"
