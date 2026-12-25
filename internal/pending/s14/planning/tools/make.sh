#!/bin/bash
# The planning of S14: rebuild every spiked Viper form from ../base and run it in Silicon, three at a time.
# usage: . <a worktree>/build/env.sh; tools/make.sh [OUT]      (OUT defaults to ../vpr; results in OUT/results.txt)
# The base files are what the frozen build of `joined` (2f6e4825) emits for ../programs/*.c
# (`cerastes verify <file> --keep-vpr=<base>`); `kw.py` and `kw2.py` rewrite them as the plan's section 2 says.
set -u
T=$(cd "$(dirname "$0")" && pwd)
B=$T/../base
O=${1:-$T/../vpr}
mkdir -p "$O"
K="python3 $T/kw.py"
K2="python3 $T/kw2.py"

# --- lists and trees owned through members (K1).  `eager-apply`: the give-back right after the loop (no later use of
# the cursor); without it: at the returns only (a6: the cursor is written after the loop).
for f in a1_last a2_holder a3_tree a4_break a5_return a7_write c2_headread n1_rounds; do
  $K "$B/$f.base.vpr" "$O/$f.kw.vpr" eager-apply
done
$K "$B/a6_append.base.vpr" "$O/a6_append.kw.vpr"
$K "$B/c3_dispose_after.base.vpr" "$O/c3_dispose_after.kw.vpr" --loop=1 eager-apply
two() {  # two kept loops in one method: the second first, its ghosts renamed, then the first
  $K "$B/$1.base.vpr" "$O/$1.tmp.vpr" --loop=1 eager-apply
  sed -i 's/\bw_h\b/w_hB/g; s/\bw_p\b/w_pB/g; s/\bw_c\b/w_cB/g' "$O/$1.tmp.vpr"
  $K "$O/$1.tmp.vpr" "$O/$1.$2.vpr" --loop=0 eager-apply
  rm -f "$O/$1.tmp.vpr"
}
two c4_two_walks kw
two n2_pairs fail_termination
# must fail
$K "$B/c1_dropfree.base.vpr" "$O/c1_dropfree.fail_leak_at_loop.vpr" eager-apply
$K "$B/c1_dropfree.base.vpr" "$O/c1_dropfree.fail_leak_at_end.vpr" eager-apply no-loop-row
$K "$B/a1_last.base.vpr" "$O/a1_last.fail_no_step.vpr" eager-apply no-backedge-package
$K "$B/a1_last.base.vpr" "$O/a1_last.fail_script_no_fold.vpr" eager-apply script-no-fold
$K "$B/a1_last.base.vpr" "$O/a1_last.fail_no_giveback.vpr" no-giveback
$K "$B/a3_tree.base.vpr" "$O/a3_tree.fail_script_no_fold.vpr" eager-apply script-no-fold
$K "$B/a5_return.base.vpr" "$O/a5_return.fail_no_exit_step.vpr" eager-apply no-exit-step
$K "$B/n1_rounds.base.vpr" "$O/n1_rounds.fail_no_giveback.vpr"
$K "$B/c2_headread.base.vpr" "$O/c2_headread.fail_head_read_while_lent.vpr"
# the cold read's two: an outer loop that never advances around a walk; an append that can lose its tail
$K "$B/r1_spin.base.vpr" "$O/r1_spin.fail_termination.vpr" --loop=1 eager-apply
$K "$B/r4_append_early.base.vpr" "$O/r4_append_early.fail_tail_lost.vpr"
for f in a1_last a3_tree a5_return; do
  sed 's/^  label l_end$/  label l_end\n  assert false/' "$O/$f.kw.vpr" > "$O/$f.fail_vacuity_end.vpr"
  awk '{print} /^    assert forperm a: Ref, b: Ref/ && !d {print "    assert false"; d=1}' "$O/$f.kw.vpr" > "$O/$f.fail_vacuity_back_edge.vpr"
done

# --- a user's predicate with a kept clause (K2)
$K2 "$B/b1_count.base.vpr" "$O/b1_count.kw.vpr" "$T/b1.spec.py"
$K2 "$B/b2_push_all.base.vpr" "$O/b2_push_all.kw.vpr" "$T/b2.spec.py"
$K2 "$B/b1_count.base.vpr" "$O/b1_count.fail_no_when.vpr" "$T/b1_nowhen.spec.py"
$K2 "$B/b1_count.base.vpr" "$O/b1_count.fail_then_wrong.vpr" "$T/b1_thenwrong.spec.py"
$K2 "$B/b1_count.base.vpr" "$O/b1_count.fail_when_weak.vpr" "$T/b1_whenweak.spec.py"
$K2 "$B/b1_count.base.vpr" "$O/b1_count.fail_no_step.vpr" "$T/b1.spec.py" no-backedge
$K2 "$B/b1_count.base.vpr" "$O/b1_count.fail_script_no_fold.vpr" "$T/b1.spec.py" script-no-fold
$K2 "$B/b1_count.base.vpr" "$O/b1_count.fail_no_giveback.vpr" "$T/b1.spec.py" no-giveback
$K2 "$B/b2_push_all.base.vpr" "$O/b2_push_all.fail_no_giveback.vpr" "$T/b2.spec.py" no-giveback
$K2 "$B/b2x_post.base.vpr" "$O/b2x_post.fail_postcondition.vpr" "$T/b2.spec.py"
$K2 "$B/b2y_nobound.base.vpr" "$O/b2y_nobound.fail_when_row.vpr" "$T/b2.spec.py"
$K2 "$B/b3_dropfree.base.vpr" "$O/b3_dropfree.fail_clause_needed.vpr" "$T/b3.spec.py"
for f in b1_count b2_push_all; do
  sed 's/^  label l_end$/  label l_end\n  assert false/' "$O/$f.kw.vpr" > "$O/$f.fail_vacuity_end.vpr"
done

# --- run: verdict, time and the first line of each error
run() {
  f=$1
  s=$(date +%s.%N)
  systemd-run --user --scope --quiet -p MemoryMax=6G -p MemorySwapMax=0 \
    timeout -k 5 300 "$CERASTES_JAVA" -Xss128m -Xmx4g -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 \
    --numberOfParallelVerifiers 1 --exhaleMode=2 "$f" > "$f.out" 2>&1
  rc=$?
  e=$(date +%s.%N)
  {
    printf '%s exit=%s %.1fs\n' "$(basename "$f")" "$rc" "$(echo "$e - $s" | bc)"
    grep '^  \[' "$f.out" | cut -c1-230 | sed 's/^/    /'
  } > "$f.res"
}
export -f run
export CERASTES_JAVA SILICON_JAR Z3_EXE
ls "$O"/*.vpr | xargs -P 3 -I{} bash -c 'run {}'
cat "$O"/*.res > "$O/results.txt"
rm -f "$O"/*.res "$O"/*.out
grep -c 'exit=0' "$O/results.txt"
