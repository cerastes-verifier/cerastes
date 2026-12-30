#!/usr/bin/env bash
# inside cerastes-m4.8: stage1_run.sh <quick|cost> ; lane F stage 1, the three settings beside each other.
B=/work/cerastes/runs/lane-f
T=/work/cerastes/tools/lane_run.sh
BIN=/work/cerastes/frozen/measure/cerastes
opts() {
  case $1 in
    today) echo "" ;;
    eh2) echo "--exhaleMode=2" ;;
    mj2) echo "--moreJoins=2" ;;
  esac
}
run() {
  # run <setting> <set> <jobs> <modes>
  CERASTES_MEASURE_SILICON=$(opts "$1") bash "$T" "$B/progs/$2" "$B/out/$1/$2" "$3" "$4" 300 "$BIN" > "$B/log.$1.$2" 2>&1
}
for s in today eh2 mj2; do
  if [ "$1" = quick ]; then
    ( run "$s" fa 3 "c23 c++20"; run "$s" fa23 2 c23; run "$s" c1c2 3 "c23 c++20" ) &
  else
    ( run "$s" c4 1 "c23 c++20"; run "$s" cost 1 "c23 c++20" ) &
  fi
done
wait
echo "STAGE1-$1-DONE $(date -u +%FT%TZ)"
