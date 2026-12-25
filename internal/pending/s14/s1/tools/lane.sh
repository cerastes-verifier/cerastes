#!/usr/bin/env bash
# lane.sh <commit> <list file> <jobs> [out log]      (default log: s14/s1/edg-backend/lane/<time>-<pid>.log)
# lane.sh --direct <commit> <dir of .c/.cpp> <jobs> [out log]
# Brings the lane ~/cerastes-lanes/s14 on the old computer to a commit object of this repository (bundle, checkout, build) and runs there, under a 24 GB user slice:
#   test mode:   scripts/run_tests.py -v -j <jobs> <the files of the list file> (one repository path a line; an empty list runs nothing);
#   direct mode: build/cerastes verify on every .c/.cpp of the directory, in the modes of OLDPC_MODES (default "c23 c++20"), <jobs> at a time, 12 GB and 300 s a run;
#                one line a run in <out log> (file, mode, exit status, seconds, first diagnostics); the full outputs in <out log>.d/ (OLDPC_KEEP=1: the kept Viper too).
# One run at a time on the lane (a lock there); at most 10 jobs.  Before the run the load of the machine is checked: with a java, a z3 or a container of anybody's there, or under 14 GB
# available, it backs off (exit 75; OLDPC_FORCE=1 runs anyway, say why).  The boot ID before and after is printed: a run a reset cut is discarded.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14
S=$W/build/s14/s1
HOST=mborland@192.168.1.167
SSH=(ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=30 "$HOST")
mode=tests
if [ "${1:-}" = --direct ]; then mode=direct; shift; fi
if [ $# -ne 3 ] && [ $# -ne 4 ]; then echo "usage: lane.sh [--direct] <commit> <list file | dir> <jobs> [out log]" >&2; exit 2; fi
commit=$1; input=$2; jobs=$3; out=${4:-$S/edg-backend/lane/$(date -u +%H%M%S)-$$.log}
case "$jobs" in [1-9] | 10) ;; *) echo "jobs: 1 to 10, not $jobs" >&2; exit 2 ;; esac
C=$(git -C "$W" rev-parse --verify "$commit^{commit}")
if [ "$mode" = tests ]; then
  if ! { [ -s "$input" ] && grep -q '[^[:space:]]' "$input"; }; then echo "empty list: nothing run"; exit 0; fi
else
  [ -d "$input" ] || { echo "not a directory: $input" >&2; exit 2; }
fi
id=$(date -u +%H%M%S)-$$
L=$S/edg-backend/lane/run-$id
mkdir -p "$L/in" "$(dirname "$out")"
R=cerastes-lanes/s14-in/run-$id
# the bundle: everything after the base commit that the lane was made from, up to the commit asked for
if ! "${SSH[@]}" "git -C ~/cerastes-lanes/s14 cat-file -e '$C^{commit}'" 2>/dev/null; then
  ref=refs/tmp/s14-s1-lane-$$
  git -C "$W" update-ref "$ref" "$C"
  git -C "$W" bundle create "$L/in/commit.bundle" "^97d618213d" "$ref" >/dev/null 2>&1
  git -C "$W" update-ref -d "$ref"
  echo "$ref" > "$L/in/ref"
fi
if [ "$mode" = tests ]; then cp "$input" "$L/in/list"; else mkdir "$L/in/probes"; cp -r "$input/." "$L/in/probes/"; fi

cat > "$L/in/remote.sh" <<'EOF'
#!/usr/bin/env bash
# Run on the old computer by lane.sh: <run dir> <commit> <jobs> <tests|direct> <modes> <keep> <force>
set -uo pipefail
R=$1; C=$2; J=$3; MODE=$4; MODES=$5; KEEP=$6; FORCE=$7
L="$HOME/cerastes-lanes"; D="$L/s14"
XDG_RUNTIME_DIR="/run/user/$(id -u)"; export XDG_RUNTIME_DIR
exec 9>"$L/s14.lock"
flock -w 14400 9 || { echo "the lane's lock was not free in 4 h"; exit 1; }
boot0=$(cat /proc/sys/kernel/random/boot_id)
nj=$(pgrep -c java); nz=$(pgrep -c z3); nd=$(docker ps -q 2>/dev/null | wc -l); avail=$(awk '/MemAvailable/ {print int($2/1048576)}' /proc/meminfo)
echo "before: boot=$boot0 $(uptime) | java=$nj z3=$nz containers=$nd available=${avail}GB"
if [ "$nj" -gt 0 ] || [ "$nz" -gt 0 ] || [ "$nd" -gt 0 ] || [ "$avail" -lt 14 ]; then
  if [ "$FORCE" != 1 ]; then echo "BACK OFF: somebody else works here (or too little memory)"; exit 75; fi
  echo "forced past the load check"
fi
if [ -f "$R/commit.bundle" ]; then git -C "$D" fetch -q "$R/commit.bundle" "$(cat "$R/ref")" || exit 1; fi
git -C "$D" checkout -q -f --detach "$C" || exit 1
git -C "$D" clean -qfd || exit 1
git -C "$D" submodule update -q --init --recursive || exit 1
t0=$SECONDS
CERASTES_BUILD_JOBS=12 nice -n 5 "$D/scripts/bootstrap.sh" --build-only > "$R/build.log" 2>&1 || { echo "BUILD FAILED"; tail -30 "$R/build.log"; exit 1; }
echo "built $(git -C "$D" log --oneline -1 | cut -c1-80) in $((SECONDS - t0)) s"
systemctl --user set-property --runtime cerastes-s14.slice MemoryMax=24G MemorySwapMax=0
if [ "$MODE" = tests ]; then
  { echo '#!/usr/bin/env bash'; echo "cd '$D' || exit 1"; echo '. build/env.sh'; echo 'export PYTHONUNBUFFERED=1'
    echo "nice -n 5 python3 scripts/run_tests.py -v -j $J \$(cat '$R/list') > '$R/out.log' 2>&1"; } > "$R/run.sh"
  systemd-run --user --wait --collect --quiet --unit="s14-run-$(basename "$R")" --slice=cerastes-s14.slice -p MemoryMax=24G -p MemorySwapMax=0 -p OOMPolicy=continue bash "$R/run.sh" &
else
  mkdir -p "$R/out"
  cat > "$R/one.sh" <<'ONE'
#!/usr/bin/env bash
# <run dir> <lane> <keep> <mode> <file>
R=$1; D=$2; keep=$3; m=$4; f=$5; n=$(basename "$f"); o="$R/out/$n.$m.txt"; a=()
[ "$keep" = 1 ] && a=("--keep-vpr=$R/out/$n.$m.vpr")
t0=$(date +%s%N)
systemd-run --user --scope -q --slice=cerastes-s14.slice -p MemoryMax=12G -p MemorySwapMax=0 -- timeout -k 10 300 "$D/build/cerastes" verify "$f" "--std=$m" "${a[@]}" > "$o" 2>&1
rc=$?
t=$(( ($(date +%s%N) - t0) / 100000000 ))
printf '%s %s exit=%s %s.%ss | %s\n' "$n" "$m" "$rc" "$((t / 10))" "$((t % 10))" "$(grep -E 'error|verified|internal' "$o" | head -4 | sed -e "s#$R/probes/##g" | tr '\n' ' ' | cut -c1-600)"
ONE
  { echo '#!/usr/bin/env bash'; echo "cd '$R/probes' || exit 1"; echo ". '$D/build/env.sh'"
    printf '%s\n' "for f in '$R/probes'/*.c '$R/probes'/*.cpp; do [ -e \"\$f\" ] || continue; for m in $MODES; do case \"\$f:\$m\" in *.cpp:c23) continue ;; esac; printf '%s\\0%s\\0' \"\$m\" \"\$f\"; done; done | xargs -0 -n 2 -P $J bash '$R/one.sh' '$R' '$D' '$KEEP' > '$R/out.log'"; } > "$R/run.sh"
  systemd-run --user --wait --collect --quiet --unit="s14-run-$(basename "$R")" --slice=cerastes-s14.slice -p MemoryMax=24G -p MemorySwapMax=0 -p OOMPolicy=continue bash "$R/run.sh" &
fi
pid=$!
t1=$SECONDS
while kill -0 "$pid" 2>/dev/null && [ $((SECONDS - t1)) -lt 60 ]; do sleep 2; done
if kill -0 "$pid" 2>/dev/null; then
  others=0
  for p in $(pgrep java); do grep -q cerastes-s14.slice "/proc/$p/cgroup" 2>/dev/null || others=$((others + 1)); done
  echo "a minute in: $(uptime) | java=$(pgrep -c java) (not ours: $others) containers=$(docker ps -q 2>/dev/null | wc -l)"
fi
wait "$pid"; rc=$?
boot1=$(cat /proc/sys/kernel/random/boot_id)
left=0
for p in $(pgrep 'java|z3'); do grep -q cerastes-s14.slice "/proc/$p/cgroup" 2>/dev/null && left=$((left + 1)); done
echo "after: boot=$boot1 rc=$rc seconds=$((SECONDS - t0)) left-over java/z3 of ours=$left"
[ "$boot0" = "$boot1" ] || echo "THE MACHINE RESET DURING THE RUN: discard it"
exit "$rc"
EOF
"${SSH[@]}" "mkdir -p ~/cerastes-lanes/s14-in"
scp -q -r "$L/in" "$HOST:$R"
rc=0
# shellcheck disable=SC2029
"${SSH[@]}" "bash ~/$R/remote.sh ~/$R '$C' '$jobs' '$mode' '${OLDPC_MODES:-c23 c++20}' '${OLDPC_KEEP:-0}' '${OLDPC_FORCE:-0}'" || rc=$?
scp -q "$HOST:$R/out.log" "$out" 2>/dev/null || echo "(no log came back)"
if [ "$mode" = tests ]; then
  if [ -f "$out" ]; then echo "PASS lines: $(grep -c '^PASS' "$out" || true)"; grep '^FAIL' "$out" || true; tail -3 "$out"; fi
else
  mkdir -p "$out.d"
  scp -q -r "$HOST:$R/out/." "$out.d/" 2>/dev/null || true
  [ -f "$out" ] && { sort -o "$out" "$out"; echo "runs: $(wc -l < "$out")"; }
fi
if [ "$rc" != 75 ]; then "${SSH[@]}" "rm -rf ~/$R"; fi
exit "$rc"
