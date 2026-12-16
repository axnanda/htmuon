#!/bin/bash
# final_v4.sh : remaining gates for v4, then the TL=8.8 benchmark of v4 against sol_g4, then mid as a whole on seeds 85-86
cd "$(dirname "$0")"
./gates_rest.sh > runs/gates_v4_rest.log 2>&1; echo GATESDONE >> runs/gates_v4_rest.log
./bench_t88v4.sh > runs/bench_t88v4.log 2>&1
./bench_t88m2.sh > runs/bench_t88m2.log 2>&1
echo FINALDONE >> runs/bench_t88m2.log
