#!/bin/bash
# verify_v6q.sh : v6 candidate (readable) against tune's mkknob5 build of v5 with tune's env, at fixed MAXIT, on sparse files;
# whole, bonus-only (TLSR=0) and rest-only (TLSB=0); plus TLSB=0 TLSR=0 against v5.
cd "$(dirname "$0")"; MX=${1:-1000000}; SD=${2:-19}; export MX SD
export ENVW="GBS=0.39436 BASEM=1.39754 A0=0.0394442 A1=0.00456341 AHI=2.77916 AHI1=25.6 CUT=8.19491 EDGEF=1.29255 GEND=0.128558 GSAMP=253 GTHR=0.34 LENMAX=31 PHB=66 TFREQF=0.946772"
export ENVR="GBS=0.321994 BASEM=1.39754 A0=0.0394442 A1=0.00456341 AHI=2.77916 AHI1=25.6 CUT=8.19491 EDGEF=1.29255 GEND=0.128558 GSAMP=253 GTHR=0.34 LENMAX=31 PHB=66 TFREQF=0.946772"
one(){ f=$1
  a=$(MAXIT=$MX SEED=$SD bin/v6cfull < $f | md5sum); b=$(env $ENVW MAXIT=$MX SEED=$SD bin/v5knob < $f | md5sum)
  c=$(TLSR=0 MAXIT=$MX SEED=$SD bin/v6cfull < $f | md5sum); d=$(GBS=0.551134 MAXIT=$MX SEED=$SD bin/v5knob < $f | md5sum)
  e=$(TLSB=0 MAXIT=$MX SEED=$SD bin/v6cfull < $f | md5sum); g=$(env $ENVR MAXIT=$MX SEED=$SD bin/v5knob < $f | md5sum)
  h=$(TLSB=0 TLSR=0 MAXIT=$MX SEED=$SD bin/v6cfull < $f | md5sum); i=$(MAXIT=$MX SEED=$SD bin/v5full < $f | md5sum); k=$(MAXIT=$MX SEED=$SD bin/v6c < $f | md5sum)
  echo "whole:$([ "$a" = "$b" ] && echo ok || echo DIFF) bonus:$([ "$c" = "$d" ] && echo ok || echo DIFF) rest:$([ "$e" = "$g" ] && echo ok || echo DIFF) off=v5:$([ "$h" = "$i" ] && echo ok || echo DIFF) compact:$([ "$a" = "$k" ] && echo ok || echo DIFF) changed:$([ "$a" = "$i" ] && echo no || echo yes) $(basename $f)"; }
export -f one
ls ../../proxy2/inst/p{10,23}_s[1234].txt ../../proxy21/inst/p{10,23}_s[1234].txt ../../proxy/inst/p{10,23}_s[12].txt | xargs -P 4 -I{} bash -c 'one {}' | sort
