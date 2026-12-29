# il-analyst-W, report 1 (table T-W), 2026-12-29

**Outcome:** T-W stands: every row of §3 for Part W holds as written; no wrong twin verified; nothing unsound found.
**Out of order:** the prototype grew into Part W itself (with its self-test cases) before this hand-back:
`S/part-w.diff`, not final until Commit R6 is cut.
Table: `S/t-w.md`; texts: `S/hand-w/`; outputs: `S/il-analyst-W/{r1,p1..p7,h1,final}/`.

## Results
- The two pins `const_mem_loop_owns_{local,param}.c`: `permission` on the base, `verified` with the patch (the flips).
  `const_mem_loop_owns_block.c`: `verified` on both.
- Local, two locals, parameter plus local, nested struct: `verified`. Store in the body, `reads` only at the entry,
  entry `write` with a back edge at the half, two atoms on one object, a call that takes the half without restating,
  vacuity: each fails at its own row. A `const` array member: the same (amount of the first slot).
- **Walking pointer (row 7): not Part W's.** `c = &a[i]` with `owns(*c)` **without `const`** is **exit 3 internal**
  ("insufficient permission", loop entry) on the base: local array, `owns_range`, scalar array (`S/hand-w/w9_walk_*.c`).
- No half plus half (the cold read's worry, `written_notauto_v` sees cell places only): the amount taken is all that is
  held, so the invariant cannot also hold a place's share (hand text `S/hand-w/h_walk_half.vpr`: fails at the entry).
  So no separation row is needed.
- Item 8: exactly those three programs change (five `.vpr`, no map, no doc example). Self-test files: base files
  byte-identical. Not compared: 25 `vlibc_source_fixture` files (my binary cannot write them from the base's checkout).

## What was run
- `v.sh base|proto` over the probes (memrun, 2 at a time); Silicon by hand on `h_walk_half*.vpr`.
- `cerastes-vir-selftest`: 6211 lowering and 2005 rejection cases, 0 problems; `run_tests.py -j 2` on the 10 new
  `const_mem_written_*` cases: 10 passed.
- Regeneration of the whole tree with the patch: `S/il-analyst-W/vpr` against `S/base/vpr`.
- `scripts/format.sh --check` in `S/w-wt`: conform. `git apply --check` of the final patch on W (`src/` still at HEAD): applies; W not changed.
- Not run: `run_tests.py` over `tests/`, `lint_viper.py` (the new amounts need lint-owner's rules), any doc build.
- `counsel`: no call.

## The patch (`S/part-w.diff`: `lower.cpp` +96/-, `selftest.cpp` +2, `selftest_cases118.inc` new)
For lint-owner, the shapes: `aw_v/aw_d := perm(q.v_T / q.d_T)` for a `const` leaf; entry `>= write/2`; place row
`kv >= write/2 && kd >= write/2`; for a `const` array part `aw_av<n>__<loop>`, `aw_ad..` := `perm` of the first slot,
assigned outside the atom's guard, a row `>= write/2` at entry and back edge, marked rows and invariant `acc` at them,
values kept (under `aw_av < write` where a write reaches the field) unless a call leaves them unsaid.

## For the orchestrator (nothing blocks)
1. Base bug, older than this session: a walking pointer with a loop `owns(*c)` is exit 3 `internal check` on a program
   that should verify or be refused. After Part E the same holds for elements with a `const` member. What pins it?
   Option: a `permission` row for the `const` case (written and removed: `written_const_apart` in
   `S/il-analyst-W/proto.py`). I would leave the code as it is and put the base bug in `m8.md`.
2. Fail closed, for the record's "Limits": a pointer that starts on a heap block (`write`) and moves to a local fails
   at the back edge (`w_move_heap_local.c`); today's form fails too.
3. For the page: an invariant cannot keep a `const` value across a call in the loop that does not restate it
   (`w_call_in_inv.c`); and a `const` array member's value is already lost on the base, with no loop clause, when the
   loop writes its element type (`w_member_value_*_noclause.c`). The second is Part E's value row (il-analyst-L).
