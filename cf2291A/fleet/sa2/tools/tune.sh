#!/bin/bash
# usage: tune.sh NAME BIN LIST REFDIR [env assignments...]
SP=/tmp/claude-0/s/688924808105/scratchpad
NAME=$1; BIN=$2; LIST=$3; REF=$4; shift 4
cd /home/user/htmuon/cf2291A
env "$@" P=${P:-4} ./benchp.sh $BIN $SP/r_$NAME $(cat $LIST) | tail -1
python3 ab.py $REF $SP/r_$NAME
