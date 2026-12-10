#!/bin/bash
# count invalid outputs in tag
grep -L "^[1-9]" out/$1/*.pts 2>/dev/null; grep -l "^0\.0000000000" out/$1/*.pts
