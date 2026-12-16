#!/bin/bash
# queue after run_q3.sh: brief 4 confirmation. TL 4.6 fresh seeds 4-6 (new dumps), K0 3/4/5; TL 8.8 seeds 1-3 (existing dumps).
cd /home/user/htmuon/cf2291A/fleet/lam/ev
while pgrep -f run_q3.sh > /dev/null; do sleep 10; done
F=$(cat files16.txt); B=fleet/lam/ev/bin_ev2
O=/tmp/claude-0/s/258686734483/scratchpad/b4c_tl4.6; export TL=4.6
./bench2.sh $O "4 5 6" "$F" "dump=$B:TDUMP=@OUT@/T_base"
./bench2.sh $O "4 5 6" "$F" "base=$B:TDUMP=@OUT@/S_base" "rep=$B:TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_rep" \
  "vf4a=$B:VF=1,VK0=4,VEND=0.6,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf4a" "vf4b=$B:VF=1,VK0=4,VEND=0.8,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf4b" \
  "vf3a=$B:VF=1,VK0=3,VEND=0.6,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf3a" "vf5a=$B:VF=1,VK0=5,VEND=0.6,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf5a"
echo "b4c 4.6 done $(date)"
O=/tmp/claude-0/s/258686734483/scratchpad/b1ev_tl8.8; export TL=8.8
./bench2.sh $O "1 2 3" "$F" "base4=$B:TDUMP=@OUT@/S_base4" "rep4=$B:TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_rep4" \
  "vf4a=$B:VF=1,VK0=4,VEND=0.6,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf4a" "vf4b=$B:VF=1,VK0=4,VEND=0.8,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf4b"
echo "b4c 8.8 done $(date)"
