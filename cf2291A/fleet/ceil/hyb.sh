#!/bin/bash
# Two-stage hybrid: textbook SA fluid phase (sol_ceil, schedule truncated at ELSTOP=HES, current state dumped)
# -> heat-bath refinement (sol_merge_ws warm-started from that order, schedule entered at EL0=HEL0) for the rest of HTL.
# stdin: instance. env: HF (fluid seconds), HES, HEL0, HTL (total seconds, default 4.6)
D=$(cd "$(dirname "$0")" && pwd); S=${TMPDIR:-/tmp}
inst=$(mktemp -p "$S"); tmp=$(mktemp -p "$S"); cat > "$inst"
TL=$HF ELSTOP=${HES:-0.6} FLUIDOUT=1 "$D/sol_ceil_run" < "$inst" > "$tmp"
R=$(awk "BEGIN{print ${HTL:-4.6}-$HF}")
INIT=$tmp EL0=${HEL0:-0.6} TL=$R LCV=1 "$D/sol_merge_ws" < "$inst"
rm -f "$inst" "$tmp"
