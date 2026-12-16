#!/bin/bash
# hs_screen.sh (syn): structure screen at judge-equivalent time, 4 samples/test (iseeds 1,2 x rseeds 1,2)
cd "$(dirname "$0")"
T7=2,10,23,3,4,16,17
python3 hs_fit.py run iid --tests $T7,1,11,14,15,6,19 > /dev/null
python3 hs_fit.py run clc4_06 --extra "clc=4:0.6" --tests $T7 > /dev/null
python3 hs_fit.py run clb4_06 --extra "clb=4:0.6" --tests $T7 > /dev/null
python3 hs_fit.py run clp4_06 --extra "clp=4:0.6 rankU=1" --tests $T7 > /dev/null
python3 hs_fit.py run clc4_03 --extra "clc=4:0.3" --tests $T7 > /dev/null
python3 hs_fit.py run clb4_03 --extra "clb=4:0.3" --tests $T7 > /dev/null
python3 hs_fit.py run clp4_03 --extra "clp=4:0.3 rankU=1" --tests $T7 > /dev/null
python3 hs_fit.py run tail95 --extra "S=pow:95:2.33" --tests 6,19 > /dev/null
python3 hs_fit.py run loo619 --extra "S=pow:95:2.33 R=band:0.02:0.98 clc=4:0.6" --tests 6,19 > /dev/null
echo SCREEN_DONE
