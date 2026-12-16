#!/bin/bash
# Brief 1 batches (a)-(c) at TL 4.6 and 8.8: dumps first, then the four variants of each (file, seed) concurrently.
cd /home/user/htmuon/cf2291A/fleet/lam/ev
F=$(cat files16.txt); S="1 2 3"; B=fleet/lam/ev/bin_ev1
for tl in 4.6 8.8; do
  O=/tmp/claude-0/s/258686734483/scratchpad/b1ev_tl$tl
  export TL=$tl
  ./bench2.sh $O "$S" "$F" "dump=$B:TDUMP=@OUT@/T_base"
  ./bench2.sh $O "$S" "$F" "base=$B:TDUMP=@OUT@/S_base" "rep=$B:TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_rep" "n1c=$B:N1=1,TDUMP=@OUT@/S_n1c" "n1r=$B:N1=1,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_n1r"
  echo "done TL=$tl $(date)"
done
