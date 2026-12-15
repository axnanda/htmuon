#!/bin/bash
# queue.sh QUEUEFILE : lines "TAG|BIN|ENV|SEEDS|FILESET" run sequentially; skips TAGs already done (dir with all pts)
cd /home/user/htmuon/cf2291A/fleet/mid
while IFS='|' read -r TAG BIN ENVS SEEDS FS; do
  [ -z "$TAG" ] && continue; [[ "$TAG" == \#* ]] && continue
  for sd in $SEEDS; do
    d=runs/${TAG}_k$sd
    need=32; [ "${FS:-m32}" == "pin8" ] && need=8; if [ -d $d ] && [ $(ls $d | grep -c pts) -ge $need ]; then continue; fi
    ./screen.sh $BIN "$sd" $TAG "$ENVS" ${FS:-m32}
  done
done < $1
