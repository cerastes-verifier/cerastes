#!/usr/bin/env bash
# step0.sh <base|tip> <stage>...: one build's Step 0 runs from its own checkout; outputs S/step0/<w>/, logs in S/step0/<w>/logs.
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b2
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written
w=$1; shift
O=$S/step0/$w; BIN=$S/step0/bin/$w; T=$S/tools
mkdir -p "$O/logs"
cd "$S/$w-wt" || exit 1
[ "$w" = tip ] && export CERASTES_EDG_SRC=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork
export CERASTES_JOBS=1
export JOBS=$(cat "$S/step0/jobs" 2>/dev/null || echo "${JOBS:-8}")
step() {
    local name=$1; shift; local t0; t0=$(date +%s)
    env MEM_ONE=16G "$T/memrun" nice -n 5 "$@" > "$O/logs/$name.log" 2>&1
    local rc=$?
    printf '%s rc=%s seconds=%s done=%s load=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" "$(cut -d' ' -f1 /proc/loadavg)" >> "$O/steps.txt"
}
for stage in "$@"; do
    case $stage in
        st) step st "$S/frozen/$w/cerastes-vir-selftest" "$O/st" ;;
        vpr) step vpr env S0_CERASTES="$S/frozen/$w/cerastes" python3 "$T/s0.py" vpr "$O/vpr" ;;
        record) step record python3 "$T/proof_c1.py" record "$BIN" "$O/rejections.txt" ;;
        texts) step texts python3 "$T/proof_c1.py" texts "$BIN" "$O/rej-out" ;;
        extra) step extra python3 "$T/proof_c1.py" extra "$BIN" "$O/extra" ;;
        listing) step listing python3 "$T/s0.py" listing "$BIN/cerastes-fe.sh" "$O/listing" ;;
        probes) step probes python3 "$T/s0.py" probes "$BIN" "$O/probes" "$W/internal/pending/m5b/p1/probes" \
                    "$W"/internal/pending/m5b-keep-written/a1/probes-audit-* "$W"/internal/pending/m5b-keep-written/a1/tables/{f3,m3,to} \
                    "$W/internal/pending/m5b-keep-written/planning/wrong" "$W/internal/pending/m5b-keep-written/planning/probes" ;;
        wrong) step wrong python3 "$T/s0.py" wrong "$BIN" "$O/wrong" ;;
        readings) step readings python3 "$T/s0.py" readings "$S/frozen/$w-probe" "$S/frozen/$w" "$O/readings" ;;
        readings-raw) step readings-raw python3 "$T/s0.py" readings-raw "$S/step0/base/readings" "$S/frozen/$w" "$S/frozen/$w-probe" "$O/readings" ;;
        readings-g) step readings-g python3 "$T/s0.py" readings-grouped "$S/frozen/$w-probe" "$S/frozen/$w" "$O/readings" ;;
        golden) step golden env CERASTES_JOBS="$JOBS" flock "$T/runner.lock" python3 scripts/run_tests.py $(cat "$S/step0/golden-frontend-files.txt") ;;
        oracle) step oracle env CERASTES_JOBS="$JOBS" python3 scripts/walker_oracle.py ;;
        dumpconf) step dumpconf "$S/frozen/$w/cerastes" --cerastes_dump_configuration ;;
        *) echo "unknown stage $stage" >&2; exit 2 ;;
    esac
done
tail -n "$#" "$O/steps.txt"
