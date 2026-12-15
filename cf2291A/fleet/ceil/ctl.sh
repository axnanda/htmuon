#!/bin/bash
# Control for the hybrid: same heat-bath refinement (sol_merge_ws, schedule entered at EL0=HEL0, HTL-HF seconds) but from
# sol_merge's own constructive start instead of a textbook-SA fluid state; the HF seconds are simply not used.
D=$(cd "$(dirname "$0")" && pwd)
R=$(awk "BEGIN{print ${HTL:-4.6}-$HF}")
EL0=${HEL0:-0.5} TL=$R LCV=1 "$D/sol_merge_ws"
