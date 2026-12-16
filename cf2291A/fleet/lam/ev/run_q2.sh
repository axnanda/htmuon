#!/bin/bash
# queue after run_b1.sh: brief 1 (d) at TL 4.6 and 8.8, then brief 4 sweep at TL 4.6 (floor under replayed baseline T)
cd /home/user/htmuon/cf2291A/fleet/lam/ev
while pgrep -f run_b1.sh > /dev/null; do sleep 10; done
F=$(cat files16.txt); S="1 2 3"; B=fleet/lam/ev/bin_ev2
for tl in 4.6 8.8; do
  O=/tmp/claude-0/s/258686734483/scratchpad/b1ev_tl$tl; export TL=$tl
  ./bench2.sh $O "$S" "$F" "base2=$B:TDUMP=@OUT@/S_base2" "n1cc=$B:N1=1,N1CNT=1,TDUMP=@OUT@/S_n1cc" "n1d1=$B:N1=1,N1CNT=1,A0=0.02877,A1=0.003836,TDUMP=@OUT@/S_n1d1" "n1d2=$B:N1=1,A0=0.01524,A1=0.002032,TDUMP=@OUT@/S_n1d2"
  echo "d done TL=$tl $(date)"
done
tl=4.6; O=/tmp/claude-0/s/258686734483/scratchpad/b1ev_tl$tl; export TL=$tl
./bench2.sh $O "$S" "$F" "base4=$B:TDUMP=@OUT@/S_base4" "rep4=$B:TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_rep4" \
  "vf2a=$B:VF=1,VK0=2,VEND=0.6,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf2a" "vf4a=$B:VF=1,VK0=4,VEND=0.6,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf4a" \
  "vf6a=$B:VF=1,VK0=6,VEND=0.6,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf6a" "vf2b=$B:VF=1,VK0=2,VEND=0.8,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf2b" \
  "vf4b=$B:VF=1,VK0=4,VEND=0.8,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf4b" "vf6b=$B:VF=1,VK0=6,VEND=0.8,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf6b"
echo "b4 done TL=$tl $(date)"
