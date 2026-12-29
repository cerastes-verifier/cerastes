# lint-owner, report 3 (S15 session 6)

Outcome: item 1 is done in W. Item 3 is a patch, `S/lint-w.diff` (applies on W, 0 refusals on its probes), but it needs one small lowering change from il-analyst-W (A below). Without that change, the lint still refuses Part W's Viper for a pointer local. No counsel call. No wrong program seen.

## A. Needed from il-analyst-W before Commit 11: the type of a pointer local
`owns(*c)` with `c` a local: nothing in the Viper says of which structure type `*c` is, so no word can say which leaf is `const`. The patch reads a root word in the head's `const` word list:
`// cerastes:const-leaves struct_0_item=0:int v_c__1:struct_0_item`
The lowering must, for each method with a written `owns` atom over a `const` leaf or `const` array member whose pointer is rooted in a pointer local that is no parameter copy (the test `fq_note_leaf_root` uses):
- record `<var_name>:<struct_suffix>` for the method (also for `owns(c->inner)`, `owns(c[i])`; a loaded pointer `s->p` needs none, its cell's suffix types it);
- in `const_leaf_words`, append those words after the type words on that method's head, and put the type's own word on that head.
The leaf table (`cerastes:struct-leaves`) cannot carry this: a structure of array members alone has no table. No older text changes.
The patch's fixtures `cm_aw_*.vpr` and all my measurements carry these words written by a script (`lint-owner/w/prep.py`), not by the tool: regenerate the five fixtures from the tool once the change is in.

## Item 1 (the word on `alloc_arr_<E>`): done, in W
- `_const_required` reads `alloc_arr_<E>`; new `_lint_array_words`: the word stands on it exactly where some local of `alloc_arr_<E>` is frozen by `fz_carr_<E>`. With the word there, the older net asks a freeze of every local of that allocation.
- I did not take your wording "a file with `fz_carr_<E>` and an `alloc_arr_<E>` without the word is refused": a frozen member array beside a `const struct item b[2]` has both, rightly (fixture `cm_carr_mixed`).
- The hand mutant (call, method and halves gone) is refused. Mutant classes `cm-array-freeze-gone`, `cm-array-word-added`; two tests in `ConstArrayLeafTests`; `cm_carr_{local,loop,range}` got the word by hand, equal to what the build of 12:57 writes.
- With that build: 118 files lowered from the `const_mem_arr_*`, `const_arr_*` tests and the page example lint clean (no Silicon).

## Item 2: for `m4.8.md` (older than the session: reproduced with `frozen/base`; not changed)
The lint refuses a lend by `reads_range` of a `const` array when the callee's `requires` reads an element (record 0075 item 11, rule RO5): exit 3 on a right program. Smallest (`lint-owner/ro5/m.c`):
```
struct item { int id; };
static int first(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 1) && p[0].id < 100) CERASTES_ENSURES(cerastes_reads_range(p, 1)) { return p[0].id; }
static const struct item cg[1] = {{8}};
int main(void) { return first(cg); }
```

## Item 3: `S/lint-w.diff` (lint_viper, lint_mutate, both test files, five fixtures)
Read only in a file that states a `const` word.
- Cell atoms (`aw := perm(R.f)`): the amount is that of the cell the invariant holds at it. Where the entry row, a place row or the back edge says "const share": the leaf is named by the word, the entry has `>= (write / 2)`, the back edge has `>= aw` and then `>= (write / 2)`.
- A leaf asked `== write` at the entry and taken by `perm` alone is refused (a guard false at the entry would ask less than `write` at the back edge).
- Array members (`aw_av`, `aw_ad`): slot 0 of one `const` member; the share rows at entry and back edge; invariants and marked rows at that amount; the positivity invariant. An accepted part is rewritten to the `write` form that the older rules read (where a blanked row opens an `if (g) {` block, the `if` takes its line).
Not seen:
- a lowering that drops the share at all three places (entry, back edge, place rows): the text is then that of a `reads` atom. Twins are the only net.
- a weakened place row is not judged (Silicon proves it as an invariant).
- a root word that states a wrong type is believed, as a witness word is.

## Measurements (the patch over W's lint)
- Probes: 60 programs of il-analyst-W's and `hand-w` lowered with `w-wt`'s binary, and its 14 self-test cases: all clean with root words (refused without the patch).
- Mutants over the 60: `cm-aw-entry` 244, `-back` 252, `-source` 212, `-amount` 182, `-mutable` 45: 0 survive. `cm-word-dropped` 1 of 141 survives (a head where my script put a root word that no atom needs); `cm-word-leaf` 2 of 62 (a heap block held in full, no half stands there; W's lint lets them through too).
- 692 files with a `const` word (base and e1): clean.
- Tests: `ConstWrittenAtomTests` (6), `CmAwClassTests`, `CmClassTests`, `CmCarrClassTests` green. Full suites on the patched copy: see the last section.
- Not run: the patch on a build of W plus `part-w.diff` with the lowering change; Silicon; `run_selftests.py`; `check.sh`.

## Also
- One wrong call of mine wrote 12430 files into `W/--help/` (the self-test binary takes its argument as a directory). I removed that directory; nothing else was touched.
- Files in W, all mine: `scripts/lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`, `scripts/testdata/part_sp/`. State: `S/lint-owner-state.md`, `lint-owner/w/state.md`.

## Full suites of the patched copy: still running at hand-back (18:34Z)
Both detached, one lint job each, PIDs 3766729 3766730  (mine; stop them if you want the cores). At 13.5 minutes: `test_lint_viper.py` 1163 of 3524 tests, `test_lint_mutate.py` 46 of 235, no failure so far; load about 50, so allow up to an hour.
`L=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s6/lint-owner/w; tail -30 $L/full_viper.log $L/full_mutate.log` (finished when the last line is `done`; failures show as `ERROR:` or `FAIL:`).
W's own two suites are therefore also not run in full for item 1; the patched copy contains item 1.
