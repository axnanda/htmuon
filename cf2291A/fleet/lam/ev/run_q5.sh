#!/bin/bash
# queue after run_q4.sh: corrected brief 4 confirmation at TL 4.6, fresh seeds 4-6 (dumps from bin_ev2, read by bin_ev3)
cd /home/user/htmuon/cf2291A/fleet/lam/ev
while pgrep -f run_q4.sh > /dev/null; do sleep 10; done
F=$(cat files16.txt); B=fleet/lam/ev/bin_ev3
O=/tmp/claude-0/s/258686734483/scratchpad/b4c_tl4.6; export TL=4.6
./bench2.sh $O "4 5 6" "$F" "base=$B:TDUMP=@OUT@/S_base" "rep=$B:TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_rep" \
  "vf4a=$B:VF=1,VK0=4,VEND=0.6,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf4a" "vf4b=$B:VF=1,VK0=4,VEND=0.8,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf4b" \
  "vf3a=$B:VF=1,VK0=3,VEND=0.6,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf3a" "vf5a=$B:VF=1,VK0=5,VEND=0.6,TREPLAY=@OUT@/T_base,TDUMP=@OUT@/S_vf5a"
echo "b4c 4.6 (fixed) done $(date)"
