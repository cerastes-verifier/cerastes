#!/usr/bin/env bash
D=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/il-analyst-l
E="python3 -I $D/edit.py"
ARITH='  assert !(((offset_of(v_s__0) + v_i__2) < 0) || (len(block_of(v_s__0)) < (offset_of(v_s__0) + v_i__2)))
  t__6 := loc(block_of(v_s__0), offset_of(v_s__0) + v_i__2)
'
LIVE='  assert (loc(block_of(v_s__0), offset_of(v_s__0) + v_i__2) != null) ==> (perm(lvloc(block_of(loc(block_of(v_s__0), offset_of(v_s__0) + v_i__2))).lv) > none)'
NEWLIVE='  assert (v_p__3 != null) ==> (perm(lvloc(block_of(v_p__3)).lv) > none)'
RANGE='  assert !((offset_of(t__6) < offset_of(p_s__0)) || ((offset_of(p_s__0) + sl_s__0) < offset_of(t__6)))'
ORD='(offset_of(res) <= offset_of(loc(block_of(p_s__0), offset_of(p_s__0) + sl_s__0)))'
CALL='  t__9 := f_strlen__7(t__6, t__5, t__8)'
$E $D/out/ts_a.vpr $D/out/a0.vpr "$ARITH" '  t__6 := v_p__3
' "$LIVE" "$NEWLIVE"
$E $D/out/a0.vpr $D/out/a1_past.vpr "$ORD" '(offset_of(res) <= offset_of(loc(block_of(p_s__0), offset_of(p_s__0) + sl_s__0)) + 1)'
$E $D/out/a0.vpr $D/out/a3_false.vpr "$CALL" "  assert false
$CALL"
$E $D/out/a1_past.vpr $D/out/a5_past_norange.vpr "$RANGE" '  // range row dropped'
$E $D/out/ts_b.vpr $D/out/b0_nonull.vpr "$ARITH" '  t__6 := v_p__3
' "$LIVE" "$NEWLIVE"
