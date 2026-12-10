#!/bin/bash
# Fuzz a solver against the brute-force optimum on tiny instances.
# usage: constraints/fuzz.sh BIN COUNT MAXN TL "FAMILIES" [IDBASE]     (run from cf2291A/, needs ./gen and constraints/brute)
#   every case: family = FAMILIES[id % #families], n = 2 + (id*7919) % (MAXN-1), seed = IDBASE + id
# output: one line per case that is invalid or below the optimum (relative gap > 1e-9), then a summary.
# env: P = parallel processes (default 4), KEEP=1 keeps failing instances in constraints/fuzzbad/
BIN="$(readlink -f "$1")"; COUNT=$2; MAXN=$3; TLV=$4; FAMS=($5); IDB=${6:-9000}
H="$(dirname "$(readlink -f "$0")")"; W=$(mktemp -d); mkdir -p "$H/fuzzbad"
export BIN MAXN TLV IDB H W KEEP; export FAMSTR="$5"
one() { id=$1; FAMS=($FAMSTR); fam=${FAMS[$((id % ${#FAMS[@]}))]}; n=$(( 2 + (id * 7919) % (MAXN - 1) ))
  "$H/../gen" $((IDB + id)) $n $fam > $W/i$id.txt; TL=$TLV "$BIN" < $W/i$id.txt > $W/o$id.txt 2>/dev/null
  line=$("$H/brute" $W/i$id.txt $W/o$id.txt | head -1)
  echo "$line" | awk -v id=$id -v fam=$fam -v seed=$((IDB + id)) '{ for (i = 1; i <= NF; i++) { split($i, kv, "="); v[kv[1]] = kv[2] }
     st = "ok"; if (v["nbud"] == 0) st = "NOFEAS"; else if (v["sol"] < 0) st = "INVALID"; else if (v["sol"] < v["best"] * (1 - 1e-9)) st = "SUBOPT";
     printf "%s id=%d fam=%d seed=%d n=%d best=%.6f sol=%.6f gap=%.4f%% nwp=%d nbud=%d\n", st, id, fam, seed, v["n"], v["best"], v["sol"], st == "SUBOPT" ? 100 * (1 - v["sol"] / v["best"]) : 0, v["nwp"], v["nbud"] }' > $W/r$id.txt
  if [ -n "$KEEP" ] && ! grep -q "^ok" $W/r$id.txt; then cp $W/i$id.txt "$H/fuzzbad/f${fam}_s$((IDB + id))_n$n.txt"; fi
  rm -f $W/i$id.txt $W/o$id.txt; }
export -f one
seq 1 $COUNT | xargs -P ${P:-4} -I{} bash -c 'one {}'
cat $W/r*.txt | grep -v "^ok" | sort -t= -k2 -n | head -${SHOW:-40}
echo "fuzz summary: total=$(cat $W/r*.txt | wc -l) ok=$(cat $W/r*.txt | grep -c '^ok') subopt=$(cat $W/r*.txt | grep -c '^SUBOPT') invalid=$(cat $W/r*.txt | grep -c '^INVALID') nofeas=$(cat $W/r*.txt | grep -c '^NOFEAS')"
cat $W/r*.txt | grep "^SUBOPT" | awk '{ for (i = 1; i <= NF; i++) { split($i, kv, "="); v[kv[1]] = kv[2] } c[v["fam"]]++; g[v["fam"]] += v["gap"] + 0 } END { for (f in c) printf "  fam %s: %d subopt, mean gap %.3f%%\n", f, c[f], g[f] / c[f] }' | sort -k2 -n
rm -rf $W
