#!/bin/bash
# calib.sh NAME TARGET OUTNAME : write fam/OUTNAME.txt = base NAME with B = ceil(mincost/TARGET)
D=/home/user/htmuon/cf2291A/fleet/bb1; mkdir -p $D/fam
read mc sc < $D/fam/base/$1.mc
b=$(python3 -c "import math;print(math.ceil($mc/$2))")
python3 $D/setB.py $D/fam/base/$1.txt $D/fam/$3.txt $b
echo "$3: B=$b min/B=$(python3 -c "print('%.5f'%($mc/$b))") smith/B=$(python3 -c "print('%.5f'%($sc/$b))")"
