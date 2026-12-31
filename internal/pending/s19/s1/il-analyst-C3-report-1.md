# il-analyst-C3, report 1: the repair of question 2231 (S19 session 1)

**Outcome: built. `c2-p/unseq_keep_rd.c` verifies again. In 33 small C23 programs no outcome differs from the base. One thing needs your word: two lines of the edit are outside S19's column.**

## The repair (`src/vir/lower.cpp`, uncommitted; `format.sh --check` clean)
- **Which call is emitted first:** the one lowered first can be emitted second. `emit_full` orders the calls by the sets (pi: smallest set first), not by creation. Seen in `c3-vpr/basesets.vpr`: `g` is lowered first (`t__0`), `z` later (`t__2`), and `f_z__3` is emitted before `f_g__2`.
- So the rule is **decided in `emit_full`**, on the emitted text (`unname_gapped_lends`): if, between a call's first `amt__`/`mn__` assignment and the call, stands a method call, `exhale`, `inhale`, `fold`/`unfold`/`package`/`apply`,
  a field assignment or an assignment of a variable the amount reads (at any depth of an `if`), the whole call takes the base's text: no `amt__`, `mn__`, step or cap; range and array sites keep their `t__` with the base's right side.
- **Differs from your wording:** per call, not per full expression. In `keep(p) == keep(p)` the first call emitted keeps its names; the second is written out. Sequenced calls whose rows stand before an earlier call (your point 1; decision 0026's base sets) are caught by the same test.
- **Outside S19's column:** the field `CallItem::lends` (near line 750) and one line in `emit_full`. No row of §2's table holds either. Everything else stands beside the 0086 helpers and in `call_atoms` and the call.
- Both walks over the written-out text visit a shared term once (a plain tree walk is exponential in the chain). Eight members lent by two calls in one expression: 162 MB in 11.7 s; base 325 MB in 24.8 s.
- **Record 0086 item 1 (yours to amend):** "Where a call, a field assignment or an assignment of a variable the amount reads would stand between an assignment of a name and its call, the call takes the text without names, steps and caps (items 2 to 4), as before."

## What else can stand between a binding and its call
| statement | can it? | evidence (`c3-p/`) |
|---|---|---|
| another call, a branch with one; an allocation or `free` (both calls) | yes: written out | `k2`, `br_first`, `alloc` |
| a call C sequences before (base sets of 0026) | yes: written out | `basesets` |
| a write of a cell | yes, a field assignment: written out | `cell_other`; self-tests `seq_noreturn_recursive_call*` |
| a write of a local the amount does not read | yes, harmless, names kept | `loc_write` |
| a write of the pointer or of the pointer cell the amount reads | no: exit 2 `unsequenced_modification`, base too | `fx_write`, `cell_write` |
| scope exit, an owner's release other than `free` | no full-expression item emits `exhale` (from the code, no probe) | |
Two calls in an initializer list are refused on the base already (`unsequenced_calls`).

## Evidence
- Probes, lane, `-b base` and `-b il-c3`: `lane-runs/il-c3-base`, `il-c3-new` (33 each, same outcomes: exit 0, but `unseq_keep_range` exit 1 `lifetime`, `unseq_keep_write` exit 1 `permission`, 3 exit 2); `il-c3-w-base`, `il-c3-w-il-c3` (`cell_before` 0, `cell_other` 1 `overflow`, both). Two, three keeping calls, over a result, a two-cell struct, give-back, nested, `&&`, `?:`, comma, a pointer assigned in an argument: all 0 on both.
- **Self-test:** 6230 cases, **4 problems, the known `mc_lend_*` four** (question 2230). New: `lend_unsequenced`, `lend_unsequenced_write` (`run_tests.py`: 2 passed).
- **`S/tools/between.py`** (new): `c3-regen` 16,765 names, **0 problems**; self-test output 2,973 names, **0**. Control on C2's trees: 274 problems in 126 files; 70 in 30.
- **`unname.py`:** regeneration 19,893: identical 15,106, restored 4,787, **failed 0**; self-test: restored 975, failed 0 (14 programs only new, 4 only base).
- Lint (lint-owner's working copy) on 10 mixed-form files: clean.

## Regeneration (`S/c3-regen`, 19,893 of 19,893, rc 0)
- **4,787 files differ from the base** (C2: 4,811), unexplained 0 (`c3-classify.txt`). By item: 1: 4,075; 2: 354; 3: 1,513; 4: 48; 5: 98.
- 136 files differ from C2's.
- **Capped (`S/c3-capped.txt`): 1,561 `.vpr` of 793 programs** (C2: 1,571 of 798; 10 files dropped, none new).

`part-a-shapes.md` has the new section "Where the amounts stay written out". Lane binary: `il-c3`, built before the walk that visits a shared term once; the Viper of the 24 emitting probes is byte-identical after it.

## Not run
Silicon on the capped programs, and on the 30 self-test programs whose text differs from C2's; `tests/`; mutants; refusal texts; C++20 probes. No counsel call. `selftest_cases74.inc` not touched.
