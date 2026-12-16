#!/bin/bash
cd "$(dirname "$0")"
../q4.sh out13 jobs13.txt arms13.txt
../q4.sh outGL1 jobsGL.txt armsGL1.txt
../q4.sh outGM1 jobsGM.txt armsGM1.txt
../q4.sh outGL2 jobsGL.txt armsGL2.txt
../q4.sh outGM2 jobsGM.txt armsGM2.txt
echo ALLDONE
