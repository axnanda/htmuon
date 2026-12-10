#!/bin/bash
# like ../benchp.sh but for the constraint set: benchc.sh BIN OUTDIR [glob-pattern under instc/, default *]
H="$(dirname "$(readlink -f "$0")")/.."
"$H/benchp.sh" "$1" "$2" $(ls $H/instc/${3:-*}.txt)
