# Audit ML (Opus, 2026-12-28, 19:46Z to 20:14Z): the lint of Part M, snapshot lm = 934aa83783 (lint_viper.py bd4b1004bbd0)
**Verdict: one blocking issue, in net 1; net 2 holds.** An object that is `const` as a whole, of a type with a `const` member, may lose the freeze of its other leaves together with their exit share, and the lint reports nothing (B1). Two should-fix: `free` and `owns_block` may take the half of a `const` leaf, which l3's exact rule refused (S1), and a right text is refused: a structure with a `const` member passed by value through a function pointer (S2). B1 and S1 are closed by a trial of 5 lines (`trial.diff`): 377 right texts clean.

[R] = run or read by me; [I] = inferred. **No Silicon run** (the briefing's share). Under `$S/audit-ml/`: `src/` programs, `g/` their texts and `vpr/` the 274 test and example texts (`frozen/m3`, through the hook), `x/*.py` the edits, `hand/` two faulty texts for Silicon, `fix/` the trial.

## Blocking
**B1 (lint_viper.py 13325, `_freeze_problem`): the freeze of a `const` object passes as a members-only freeze.** The rule accepts `set(given) == leaves` or `set(given) == consts`, and nothing says which of the two the local needs. For `const struct item c = {1, 2};` with `struct item { const int id; int count; }`: the freeze of `c.count` dropped and its exit rows and `exhale` at `write` is clean [R: `x/cobj.py`, a local and a by-value parameter; `x/fz.py`, the three `const_mem_const_object_*` texts]. The same edit over `const struct plain` (no `const` member) gives 5 reports [R].
- Then `*(int *)&c.count = 2` meets `write`: a wrong verification [I, from `row-shapes.md` (a) `a_silent_nofreeze_noshare`: verified]. `hand/const_object_store_members_only.vpr` is that text of `const_mem_const_object_store.c`, lint clean [R]; Silicon on it would settle the [I].
- One place does it: `Var::frozen_members` true where it must be false (encode.cpp near 51213 and 11650; lower.cpp 6395, 6648 and 6671 all read that flag). `check_program` cannot see it: the VIR does not say that an object is `const` as a whole [R: check.cpp 6380-6424].
- It is hit only when exactly the leaves outside the word are dropped (always so for a type with one mutable leaf). A freeze that misses one of several is refused.
- The owner's classes do not show it: `cm-freeze-leaf` has 3 survivors over `const_mem_const_object.c` and `cobj.c` [R]. The self-test files behind "0 survivors" hold no such object.
- What catches it today: `const_mem_const_object_store.c`, a local. I found no `const_mem_*` must-fail test for a `const` by-value PARAMETER of such a type with a store into the mutable member [R, grep]: owed.
- Fix, tried: the map's messages already say "of the `const` members of `x`" or "of the `const` object `x`" (lower.cpp 6527); the lint compares that with the leaves given. All of the above is then refused. It ties the leaves to the flag, not the flag to the declaration: that part stays an admission, beside the one of item 13 ("a frozen local is exactly a `const` object").

## Should fix
**S1 (12596, `_const_contract`): the half of a named leaf passes in the `requires` of `free`, and of a function without a body under `owns_block`.** An accepted half is rewritten to the form without an amount before the older rules read the text, so the exact typed view of record 0047, which refuses it in l3 ("leaf (0,): `acc(..)` is expected here"), no longer sees it [R: `x/uaf.py`, `x/misc.py`]. `free` in lm: clean; over a type without `const` members: refused in both. `destroy(p)` without a body: clean in lm for the `const` leaf (l3 accepts it for any leaf).
- Effect: the caller's rows ask `write`, `free` takes half, the caller keeps half, and `free(p); return p->id;` has only the rows `perm(..) > none` and the flag, which pass: a use after free verified [I]. Text: `hand/use_after_free_half.vpr`, lint clean [R]. Record 0078 item 10: `free` and `owns_block` ask `write` of every leaf.
- Fix, tried: a half of a named leaf is refused in a list that holds the block's liveness cell in full (`program_start` aside). No half stands in such a list in 306 right texts [R: `x/scan.py`].
- Owed with it: a mutant class (none of `cm-*` makes this edit), and a must-fail test that reads a `const` member after `free` (I found none [R, grep]).

**S2 (the net at 13272): a right text is refused.** A call through a function pointer that takes such a structure by value (`typedef int (*op)(struct item s);`, `src/disp.c`): 1 report, "`v_arg0__0` is a local of a structure type with `const` members and has no freeze", in `fnptr_call_1` [R]. The text is as built: `check_program` leaves a dispatcher's copies whole on purpose (check.cpp 6386-6399, `fn_dispatch`) [R]. None of the 274 regenerated texts shows it [R], so these tests do not turn the lint stage red; the first one with the shape will. Fix [I, not tried]: accept an unfrozen copy in `fnptr_call_<k>` alone, with all its cells at `write` and no store after its copy-in; and a test.

## Net 1, the runs [R]
`x/fz.py`, each fault alone. 85 frozen locals of the 46 self-test files and a third of the C23 test texts, and 40 of twelve probe programs (two types, nested, two locals of one type, parameters, array members, `bool`, enumeration and pointer members, `switch`, `goto`, a loop):
| fault | edits | clean |
|---|---|---|
| one leaf's freeze dropped with its exit share | 217 | 4, all B1 |
| the same leaf's freeze under `if (false)`, exits at `write` | 217 | 4, all B1 |
| the leaf's freeze dropped alone; twice; under `if (true)` | 217 each | 0 |
| the whole freeze dropped, alone; with the exits | 125 each | 0 |
| another local of the type frozen in its place, alone; with the exits | 46 each | 0 |
| an array member one short, one long, 0 or 1 | 116 | 0 |
| a quarter; the flag cell at `none`; the flag cell dropped | 188 each | 0 |
| the freeze behind the next store | 68 | 0 |
**The word** (`x/ct.py`, 20 texts): dropped from one head 70, from all 22, a leaf dropped everywhere 20, a coarser path 7, two types' words exchanged 3: all refused. A leaf renamed everywhere: 29, 1 clean (`const_mem_loop_owns_block.c`: no allocation, no leaf table, no half in the file). A mutable leaf added everywhere: 29, 7 clean, all in texts with no freeze of the type; it weakens the lint there and changes no permission.

## Net 2, the runs [R]
`x/ps.py`, 30 texts, 90 halves of `program_start` (scalar leaves and ranges): whole, `write` in two spellings, `write / 1`, `1/1`, 3/4 in two spellings, `write - none`, a conditional amount, and the half stated twice (158): **0 clean.** By hand in `globs2.c` (`x/ps2.py`): a second half by a clause of its own, a guarded one, a range or `block_of`; another global's leaf in its place; the witness entry dropped or exchanged with the leaf at `write`; the word dropped: all refused.
The trusted text is tied both ways (a half without the sentence, the sentence without a half). Note: the sentence is searched, not matched whole, so a text that says more passes.

## The other rows [R]
- **Atoms.** A leaf that no word names at the half, in one list or both: refused (the clean edits are named leaves: S1). A named leaf at `write` in one list: refused, but not where the place stands in one list only (a result: `const_mem_two_atoms_result.c`; a global read out: `const_mem_two_atoms_global.c`). At `write` in both lists: clean, the text of `owns(p->id)`; fail closed for an automatic or static object. For a RESULT of a function without a body that is no refusal: the caller would hold `write` of the leaf [I]. To be written down.
- **Amounts other than none and the half** (3/4, a quarter, `none`, the word `write`) in a contract: clean for any leaf, the same in l3. Silicon checks them where there is a body; in an `ensures` without one, nothing does. Older.
- **Caller and return rows:** `>=` for `==` at a leaf that no word names: 36 edits in two spellings, 0 clean.
- **Distinctness conjunct:** dropped, turned to `==`, or over the wrong pair in a function with a body: clean, as its report says; it stands in a `requires`, which Silicon checks at the call. In `fnptr_ext_<k>` against `fnptr_call_<k>`: refused.
- **`f__wf`:** a fact `p != q` (or `p == q`) added to an antecedent is clean, the same in l3. So item 10's "no fact from a pair of the `ensures`" has no lint rule.
- **Loops:** no rule asks for a value row, for any leaf; leaving one out only loses knowledge [I]. Not run as edits.

## Admissions to write down
1. **Nothing ties the word to the declaration.** One `const` leaf taken out of the word, the freeze and the exits, or out of the word and `program_start`: clean [R: `x/adm.py`]. One flag does it (`StructMember::is_const`, encode.cpp 61627), since word and amounts both read it. The nets are the must-fail tests per member kind.
2. B1's flag, once the fix is in. 3. A result's leaf at `write` (above).

## Audit L3
**SF-A closed:** both edits between two calls of one expression refused (3 and 1 reports; l3: 0) [R]. **SF-C closed:** the 3 edits of `sf_loop.c` refused [R]; `sf_diff.c`'s 3 stay clean, L3's note. SF-B is not built, as the owner reports.

## Right texts [R]
46 self-test files and 60 of `base/vpr`: 0 reports in lm (the 60: 0 in l3 too). 274 test and example texts: 2 reports, both `constants_find_error.c` (C23 and C++20), the same in l3; lint-owner-c reports a later fix (`ro_result_split`), which is not in this snapshot and which I did not read. 16 probe programs clean; `disp.c` is S2; `globs.c` has 4 reports, and so has its twin without `const` members (record 0064 item 17: a `static` local of a type with no allocation): older. `ConstMemberTests`, `PointerGlobalTests`, `GuardedRowTests`, `CmClassTests`: 42 tests OK.

## Not reached
Silicon on the two hand texts; the whole suites; two thirds of the C23 test texts and the C++20 ones for the freeze edits; loop rows as edits; C++ probe programs of my own.
