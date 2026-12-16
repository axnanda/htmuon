#!/bin/bash
cd "$(dirname "$0")"
../q4.sh outA jobsA.txt armsA.txt
../q4.sh outA24 jobsA.txt armsA24.txt
../q4.sh outB jobsB.txt armsB.txt
../q4.sh outC jobsC.txt armsC.txt
echo ALLDONE
