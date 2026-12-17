#!/bin/bash
# mk_r3.sh R2 OUT : r3 = r2 + c03 B (mkc03b.py) + c06 (mk_c06.py) + c10 (mkcand.py) + c12 (mk_c12.py) + c12_edits.py
set -e; D=$(dirname "$(readlink -f "$0")"); T=$(mktemp -d)
python3 $D/mkc03b.py "$1" $T/a.cpp; python3 $D/mk_c06.py $T/a.cpp $T/b.cpp; python3 $D/mkc10.py $T/b.cpp $T/c.cpp
python3 $D/mk_c12.py $T/c.cpp $T/d.cpp; python3 $D/c12_edits.py $T/d.cpp "$2"; rm -rf $T
