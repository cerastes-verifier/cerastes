# Audit G: NO WRONG PROGRAM VERIFIES (233 probe files, 387 end-to-end runs of my own, none blocking). Two should-fix, neither unsound.

Snapshot 19e827d65d against Commit 3 (9604346b7e), binary `frozen/g2a`. [R] = I ran or read it in this audit; [I] = inferred. Probes `audit-g/p/`, outputs `audit-g/out/` (g2a), `outbase/` (frozen base), `outg1a/`;
emitted Viper `audit-g/vpr/`. C probes ran in c23 and c++20 unless a line says otherwise. Where a probe states values, the same file compiled with gcc-16 / g++-16 and run is the oracle (`native.sh`, `ck.h`).
No `URGENT.md`: nothing to put in it.

## Blocking
None.

## Should fix
1. **A CORRECT program ends in exit 3: a holder of a read-only CELL block that lends on its own `reads(p->m)` parameter.** Fail closed. [R]
   - `p/v03.c` (the parameter is a pointer to the block's own structure type), `p/v07.c` (to ANOTHER structure type with an `int` member), `p/v10.c` (the block is a `const` SCALAR whose address is taken:
     Commit 3's shape; `frozen/g1a` gives the same exit 3, `outg1a/`). Text: "internal check: Silicon's own check of the precondition of `getm` ... insufficient permission to access loc(member(v_p__0, 1), 0).v_int".
   - What verifies: the same with a `const` ARRAY held (`v09.c`, on the base too), with a bare `reads(*p)` `int` parameter (`v05.c`, `v06.c`: the own-amount text of 0075 item 9), with the mutable twin under `reads` atoms (`v08.c`).
   - Cause [R]: the family of Audit G1's should-fix 1, a third site. The lend of a member place keeps the plain `perm(..)` amounts ("no member path" in `own_param`), and Silicon finds the held cell only after a case
     split. With `if (loc(member(v_p__0, 1), 0) == loc(member(loc(GB_A__0(), 0), 1), 0)) { }` added by hand in front of the lend's rows, `f_h5` verifies (`vpr/v03_split.vpr`, Silicon alone, 15.5 s; the one error left is my
     probe's own subtraction in `main`). Where [read, not built]: the split list of a call, `src/vir/lower.cpp` about :20780 to :20795 (`split(low::bin(BinOp::Eq, c.recv, a->qb))`); `held_cells` serves `result_splits` and the loop only.
   - The shape is common: any function that names a `const` configuration structure (or a `const` scalar by address) and passes a structure-pointer parameter on. Build the split there, or list the limit in item 4/5 and pin it.
2. **For GL2 (the lint): the lint refuses the Viper of one of the tree's own new tests.** [R] `tests/memory/const_stat_struct_two_pointers_result.c` (c23, Viper through the no-Silicon hook, with its map; `vpr/lint1/`):
   lines 190 to 195, the six rows `assert perm(..) >= <amount>` of the lend of TWO structure members in one call (`pick(&P.x, &Q.x, 3)`): "this line uses a `const` structure's block in a place the lowering does not write it". The
   snapshot's `scripts/lint_viper.py` and the live `g2-wt` file of 20:29Z both say so; my `p/sp01.c` (`f3`, `f5`) gets the same 12 lines; one member per call, and a member beside a scalar block (`f4`), pass. The lint stage
   of `check.sh` would be red on that test. (Not a soundness matter: the lint refuses too much.)

## Notes
3. **`__wf` can be vacuous where a `requires` contradicts a leaf's value, and then hides another fault of the contract.** `p/wf02.c`, `f5`: `requires(K.n == 4)` (it is 3) and `ensures(r, r == 1 / (x - x))`: the division is not
   reported; the call is (`precondition`, L34). The function can never be called, and the base does the same for any unsatisfiable `requires`. Not unsound: no execution reaches the contract.
4. **Shapes a lint of exact texts must tie to something** (the orchestrator's question): (a) the new `__wf` row `requires hv_g<id>_m<k>.._{pre,post} == <literal | null | loc(GB_h(), 0)>` is not vacuous with a WRONG literal: it
   silently checks the contract under another value (a division by `K.n - 3` would pass); the lint has to read the value from `program_start`'s row of the same leaf (id and member path are in the ghost's name). (b) The
   splits `if (v == loc(member(loc(GB_..(), 0), k), 0)) { }` are harmless only with an EMPTY body. (c) A holder's `requires` is assumed for a function nobody calls in the unit: its group must be `program_start`'s byte for byte.
5. **A form beyond item 5's list of places is accepted:** an atom on the POINTEE of a pointer leaf, `requires(cerastes_owns(*K.p))` (`p/pa01.c` verifies). It is the existing atom of a place reached through a load; the base read is the
   block's. Attacked: `pa03.c` (not vacuous; a caller that does not own the target is `permission`; the frame is right). Held; for the record's list or a pin.
5a. **The orchestrator's observation (the lint-owner's `ret.c`, `store.c`): the block's address RETURNED or STORED through a pointer local is accepted** (`const int *p = &K.x; return p;`, `hh.p = p;`, `gp = p;`), though
   record 0078 item 9 and 0075 item 11 (c) list it as refused; the base does the same for a `const` array (`p/rtb.c`, `outbase/`). **No wrong program in it** [R, both modes]: the pointer is a value and every use is paid in
   permission. `rt01.c`: a store, and a read with no atom, through such a result fail in a holder and in `main` (`permission`, `lifetime`, `null-dereference`), `check(false)` beside it fails. `rt03.c` `ensures(r, cerastes_owns(*r))`:
   `permission` at the return. `rt04.c` `ensures(r, *r == 4)`: `permission` and `postcondition`. `rt06.c`, the accepted form (`reads(*a)` in and out, `r == a`): the read verifies, the store is `permission`. `so01.c`, a local
   structure's member: `*hh.p == 4` verifies in a holder, a reader that does not hold the block gets its share by `reads(*t->p)` and returns the value, the store and a callee with `owns(*t->p)` are `permission`. `so03.c`, a
   mutable global pointer: the same; a reader with no atom on the pointee is `permission`. `xf01.c`, callees of another file (contracts without bodies, the block of external linkage): a store through a result with
   `ensures(r, cerastes_reads(*r))` that may be the block is `permission`, a sink that owns is `permission` at the call, a sink that reads leaves the values and `check(false)` fails.
   **Two shapes end in exit 3 instead of a message (fail closed):** `ensures(r, cerastes_reads(*r))` on such a result (`rt02.c`, `rt05.c`: "Silicon's own check of the postcondition of `ret_reads` ... insufficient permission to
   access res.v_int": the holder cannot give a share on top of the group it gives back), and a reader of the stored pointer that holds the block itself (`so02.c`: the internal check at the call, the lend-and-hold that the named
   row catches only for an address written in place). The record's list wants the words "by its name" (or a pin of these forms).
6. **A `const` structure of a self-referential type** (`struct node { int v; struct node *next; }`, `p/ls01.c`) is accepted (the pointer leaf to a mutable node); the store through the `const` head fails. Held.
7. **No end-to-end test in `tests/` where a contract's well-formedness needs a leaf's value** (the new `__wf` fact): only the self-test cases `cstg_wf_values{,_zero,_overflow}`. End to end it holds: `p/wf01.c` verifies (`x * K.n`,
   `100 / K.in.d`, a `bool`, an enumeration and a pointer leaf in a clause), `p/wf02.c` gives `division-by-zero`, `overflow` and, for a term that has nothing to do with the block, `division-by-zero` again.
8. **Time (fail closed):** two structures of 9 and 13 leaves with member arrays in one `main` with a loop and a contract: over 300 s in both modes (first form of `fo02.c`); `cp01.c` (copies in `main`, one in a loop): over 300 s
   in c23, done in c++20. After each timeout I looked for prover processes of mine: none left.
9. **Front end, not this part's:** C++ accepts `bool m = 5` in a braced list (ill-formed by narrowing; g++ refuses); the base does so for a mutable structure (`p/cvb.cpp`, `outbase/`). The value is `true`.
10. **Texts that name the wrong cause (each fail closed):** `{1, {"abc"}}` for a `char s[4]` member is refused as "an array member initialized without its own braces"; `unop f = T.f;` in C as "an initializer of a function
    pointer that is not a function's name" (the C front end folds the member; `p->f` is the way); `(0, g).in.y` is accepted in C (value right) and refused in C++; `int *a = g.a;` of a pointer leaf to a mutable array is refused in C ("an operation whose type is not
    what its operands give") and verifies in C++ (`p/pl14.c`).
11. **`--keep-vpr` writes into the current directory:** my first use wrote `v06.vpr(.map)` into `$W`'s root; moved into `audit-g/vpr/` at once (`git status` clean after). `keep.sh` and `emit.sh` now run from `audit-g/vpr`.

## The orchestrator's points
- **`wf_method`, `ghost == the leaf's value`:** true in every program [read + run]: the row stands only behind a global key with a member path whose leaf `read_only_leaf` finds, for a block the function holds; a pointee `*g.p` is a
  derived key and has no such leaf path; `g.in` copied is a local. The values are `program_start`'s (`vpr/c23/ct01.vpr`: `requires hv_g0_m0_pre == 3`). Vacuity: note 3 only.
- **Element of a member array, pre and post agree under `leaf_meets`:** true (never written); `ensures(r == g.a[i] + g.b[i])` is still `overflow` (no element value in `__wf`), as the report says.
- **`held_groups`, `lv` in the first entry only:** `own_live_perm` is the one reader of `lv` and tests null; `own_cell_perm`, `older_text`, `own_value_cells` read `sfx` and the block. The liveness cell of a member block IS the
  block's (`member_lv`), so the first entry carries it whatever the first leaf is (a structure whose only or first leaf is an array: `p/ar01.c`, `ar02.c`). Amounts are not a soundness matter in any case: every amount is checked by Silicon.
- **`held_cells`, `result_splits`, the loop:** `CaseSplit` statements over equalities, no fact [read]; `p/sp01.c`: a store through a pointer that may be either block's cell is `permission` in the loop and behind a result, and
  `check(false)` fails behind both.
- **Folded reads, the RIGHT leaf:** `fo02.c`, `fo04.cpp` verify with native values (nested structures with members of one name, two arrays of one type, an element index, `case`, an array bound, `constexpr` locals); the ten
  wrong claims of `fo03.c` and the five of `fo05.cpp` each fail. At file scope before the initializer is read (`static_assert`, another object's initializer): refused (`fo01.cpp`). Designators out of order, brace elision,
  default member initializers, base classes, constructors, anonymous members, bit-fields, unions: refused.
- **`exposed_read_only_`:** C++ `extern const T g = {&h}` and `inline const`: `h` is unknown in `main` (`pl05.cpp`, `pl06.cpp`: `check`). C external linkage keeps `h` known at `main`'s start (record 0041 item 3 (d)).
- **Question 1529 (`cerastes_live` only):** `p/lv01.c`: `&g.x`, `&g.in.y`, `g.a`, `&g.a[2]`, `&g`, `&K` and two parameters on one block: accepted, `check(false)` behind them fails; a read through the pointer is `permission`; a
  callee that keeps the liveness is `permission` at the holder's return.

## Attacked and held [R]
- **`write` anywhere:** `program_start` gives every leaf once at `write / 2` and ONE liveness row (`vpr/c23/w01.vpr`; `dups.py` over 20 emitted programs: no permission term twice in any `requires` or `ensures`, one `lv` row per
  block). Stores through `(struct S *)&g`, `(int *)&g.x`, `(char *)g.s`, a pointer to each leaf kind (int, bool, char, enum, data pointer, function pointer, both arrays, a nested leaf), in loops, in `main`, a whole copy into
  `g`, `const_cast`, `memcpy` / `memset` / `strcpy` into the member, `free`, `owns(*p)`, `owns(p->x)`, `owns_range`, `owns_block`, a predicate, `owning`: each `permission` / `invalid-free`, or refused where the address is written
  in place (`w01` to `w23`, `rf*`, `os01`; also under `--strict-init` and `--strict-owner`).
- **A leaf without its rows:** a callee that keeps the share of one leaf (int, bool, char element, enum, nested long, int element, data pointer, function pointer): `permission` at the holder's return or before the next
  holder's call (`hl01.c`, `hl02.c`); recursion, a holder that calls a holder that calls it back, callbacks from a `const` table whose target reads another block (`ho01.c`, `fp01.c`, `fp02.c`: the dispatcher's caller holds it).
- **Liveness:** three structures beside a `const` array, a scalar block, a literal, a frozen local structure, a mutable structure, `owns` / `owns_range` / `reads` / `live` parameters, `argv`, string parameters, whole-structure
  lends, `static` locals of one name: every reached `check(false)` fails (`v01`, `vc01`, `mg01`, `wl01`, `st02`, `lv01`, `rr01`; the tests' `live_{1,2,3,4,10}_false` as their headers say).
- **Values:** every leaf kind, designators in order, omitted leaves, nested braces, tentative definitions (zeros; a later definition's values), enum constants, `sizeof`, casts, `&h` before `h`'s definition, a copy of a
  `constexpr` structure, 22 conversions each alone (`cv*`: exact ones verify with the native value, inexact ones are `conversion`), 29 address forms (`ad*`: the accepted ones read the right cell; a step out of a member is
  `permission` or `out-of-bounds`). Weak (three spellings), alias, section, visibility, `_Alignas`, asm label, `thread_local`, `volatile`, `extern` without a definition, a common symbol, a dynamic initializer: refused (`k*`).
- **Pointer leaves:** nothing of the target comes with the leaf (`pl01`: `permission`, value unknown in a holder); two leaves on one object; a target that is a `static` local; a read-only target of any kind, a literal, an
  element or member address: refused (`pl08` to `pl13`).
- **Copies:** initialization, assignment, by-value argument and result, a nested member, in a loop: values right, the copy writable, the block unchanged, a frozen copy not writable (`cp01`, `cp02`, `sv*`, `sh01`).
- **Contracts and loops:** a member and an element in `requires`, `ensures`, an invariant, a loop measure; an index out of range or unbounded is `out-of-bounds`; wrong claims fail (`ct01`); a function's `decreases`, `old`, a
  quantifier, `pure`, a predicate, a lemma, a contract without a body, `main`'s: the 37 `rejected` tests. **Header (question 841):** a header's contract over a member of a structure that the including file declares itself
  (`static const`, `constexpr`, with and without a body, integer, nested and element) is refused (`hd_*`, `hdx_*`, `hdy_*`, `hdz`); an `extern` object defined in the file is accepted, and no other file can rely on it (its
  contract without a body is refused there).

## Proofs and evidence, rerun with g2a [R]
- **Viper of the base's tests:** 34478 files regenerated from `base-wt` and the 38 `vlibc_source_fixture` files from `g2-wt` (the root compiled into the binary): 34516 compared with `$S/base/vpr`, **0 differ**.
- **Commit 3's own `const_stat_*` tests** (94 files, 240 Viper and map files), `g1a` against `g2a`: **0 differ** (item 8's split stands in none of them).
- **Refusals:** all 6483 runs of the base (6190 `verify`, 293 front end): **16 differ**, the 8 flipped files in both modes (G1's four, the two approved, the two of questions 1526 and 1527); the four of G2 verify end to end in
  both modes (`out-tf/`). The first pass carried the no-Silicon hook; the fixture and front-end runs were made from `g2-wt` / `g2a-wt`.
- **Self-test:** 5597 / 1792, 0 problems; the base's 10994 files: 0 missing, 0 differ; 100 new `.vpr`; Silicon over the 100: each as its `expect:` lines (67 error, 33 verified).
- **New tests** (126 files), run one by one with the frozen binary (not through `run_tests.py`): the 37 `rejected` ones give their tag and line in each mode; the 59 `error` twins, 116 runs: each exactly the categories and
  lines of its header; the 30 `verified` ones, 58 runs: all verified. None timed out. `native-ok` not compiled by me.
- **The diff** (`src`): no `inhale`, `assume` or axiom; `k.trusted` in self-test cases only; the two widened conditions (`key_is_global(kr)` without `path.empty()`, `!is_array()` without `!is_struct()`) reach only programs
  with a read-only structure, which the base refused (and the regeneration is byte for byte).
- **Implementers' claims:** edg-backend-b's 34516 / 0 and 16 flips: reproduced; its 40 refused forms and drafts: not rerun as such. il-analyst-l-b's self-test numbers, Silicon 100 of 100, `contra_req`, `elem_ens`: reproduced
  with my own files; its times: not measured. il-analyst-v-b's pointee rule: reproduced (`pl01`, `pl02`). T-F: reproduced.

## Not reached, not determined
- Two translation units (an `inline const` structure or a header's `static const` read by two files with different macro texts): the tool reads one unit; what would settle it: the linking rehearsal of record 0076.
- `run_tests.py`, `check.sh`, `viper_mutate.py`, `native-ok` of the new tests: not run. The lint beyond should-fix 2 and note 4: GL2's.
- The EDG configuration and `il_def.h` layout: the diff touches no build file and no EDG file [R `git diff --stat`]; `--dump_configuration` not rerun.
- `cp01.c` in c23 and the first `fo02.c`: no verdict (300 s). A whole structure of more than four members lent to `reads(*p)`: not tried (the known old limit).
