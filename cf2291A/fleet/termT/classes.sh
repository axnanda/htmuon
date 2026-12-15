#!/bin/bash
# class file lists (old proxies + proxy v2 renamed v*), seeds per class for ~100 pairs
P=../../proxy/inst; V=../alpha/pv2
L1="$(for t in 02 06 14 15; do echo $P/p${t}_s1.txt $P/p${t}_s2.txt $V/v${t}_s1.txt $V/v${t}_s2.txt $V/v${t}_s3.txt $V/v${t}_s4.txt; done)"
SP="$(for t in 10 23; do echo $P/p${t}_s1.txt $P/p${t}_s2.txt $V/v${t}_s1.txt $V/v${t}_s2.txt $V/v${t}_s3.txt $V/v${t}_s4.txt; done)"
L2="$(for t in 01 11 19 24; do echo $P/p${t}_s1.txt $P/p${t}_s2.txt $V/v${t}_s1.txt $V/v${t}_s2.txt $V/v${t}_s3.txt $V/v${t}_s4.txt; done)"
MID="$(for t in 03 04 08 16 17 21; do echo $P/p${t}_s1.txt $P/p${t}_s2.txt $V/v${t}_s1.txt $V/v${t}_s2.txt $V/v${t}_s3.txt $V/v${t}_s4.txt; done)"
CON="$(for t in 05 09 12 18 22 25 07 20 13; do echo $P/p${t}_s1.txt $P/p${t}_s2.txt $V/v${t}_s1.txt $V/v${t}_s2.txt $V/v${t}_s3.txt $V/v${t}_s4.txt; done)"
