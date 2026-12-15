#!/bin/bash
# showq.sh QUEUEFILE [BASETAG] : compare each completed variant vs base
cd /home/user/htmuon/cf2291A/fleet/mid
BASE=${2:-b0}
while IFS='|' read -r TAG BIN ENVS SEEDS FS; do
  [ -z "$TAG" ] && continue; [[ "$TAG" == \#* ]] && continue; [ "$TAG" == "$BASE" ] && continue
  ok=""; for sd in $SEEDS; do [ -d runs/${TAG}_k$sd ] && [ $(ls runs/${TAG}_k$sd | grep -c pts) -ge 32 ] && ok="$ok $sd"; done
  [ -n "$ok" ] && python3 cmp.py $BASE $TAG "$ok"
done < $1
