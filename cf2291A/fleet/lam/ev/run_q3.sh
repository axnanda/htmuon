#!/bin/bash
# queue after run_q2.sh: events-vs-time decomposition. TL 8.8 with the controller vs TL 8.8 replaying the TL 4.6
# baseline T(el) table (same temperature path, 1.9x events), plus TL 4.6 plain for reference, all concurrent.
cd /home/user/htmuon/cf2291A/fleet/lam/ev
while pgrep -f run_q2.sh > /dev/null; do sleep 10; done
F=$(cat files16.txt); S="1 2 3"; B=fleet/lam/ev/bin_ev2
O=/tmp/claude-0/s/258686734483/scratchpad/evtime
mkdir -p $O; ln -sfn /tmp/claude-0/s/258686734483/scratchpad/b1ev_tl4.6/T_base $O/T46
./bench2.sh $O "$S" "$F" "c88=$B:TL=8.8,TDUMP=@OUT@/S_c88" "r46=$B:TL=8.8,TREPLAY=@OUT@/T46,TDUMP=@OUT@/S_r46" "c46=$B:TL=4.6,TDUMP=@OUT@/S_c46"
echo "evtime done $(date)"
