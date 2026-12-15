#!/bin/bash
# the r4 build with the cache switched off at run time (scaffolding cost only)
CACHE=0 exec "$(dirname "$(readlink -f "$0")")/rf_r4" "$@"
