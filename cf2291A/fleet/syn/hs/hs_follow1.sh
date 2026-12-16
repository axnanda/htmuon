#!/bin/bash
# hs_follow1.sh (syn): 8-sample follow-up on tests 17 (iid refit at equal g4 observables vs structure) and 3
cd "$(dirname "$0")"
I8="--iseeds 1,2,3,4 --rseeds 1,2"
python3 hs_fit.py run iid --tests 17,3 $I8 > /dev/null
python3 hs_fit.py run iid17b --extra "S=band:3:97" --tests 17 $I8 > /dev/null
python3 hs_fit.py run iid17c --extra "S=band:4.5:95.5" --tests 17 $I8 > /dev/null
python3 hs_fit.py run clc4_06 --extra "clc=4:0.6" --tests 17,3 $I8 > /dev/null
python3 hs_fit.py run clp4_06 --extra "clp=4:0.6 rankU=1" --tests 17,3 $I8 > /dev/null
echo FOLLOW1_DONE
