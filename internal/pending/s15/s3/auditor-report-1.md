VERDICT: PASS. No wrong program verified: 0 blocking, 2 should fix, 6 notes; 308 end-to-end runs of the frozen `a1` binary (the only `verified` is the project's own `const_arr_ptr.c`, my sanity run) and about 1,000 accept/refuse runs through the no-Silicon hook; six programs not determined (time-outs under load), each covered by splits that hold.

Audit A of S15 session 3 (soundness-auditor, Fable; 2026-12-27 17:05Z to 18:20Z). Snapshot `a1` = `8a045b99b8`, base `e43d993730`; frozen binary `$S/frozen/a1/cerastes` (copied to `$S/audit-a/cerastes`), base binary `$S/frozen/base/cerastes`.
Everything here is [R] (a command or a file of this session, under `$S/audit-a/`) unless marked [I]. The machine ran at load 40 to 80 the whole time (four sessions): three of my larger probes did not finish in 300 s, and they are listed as "not determined", never as held.

## 1. Blocking

None. No program of mine that must fail was reported `verified`, in either mode, by the frozen `a1` binary. No `URGENT.md` was written.

## 2. Should fix (none is a wrong verification)

S1. **The comparison "no program of the base changes its Viper" has a hole of 25 programs.** Reproduced: `python3 $S/tools/cmpreg.py $S/base/vpr $S/pa1/vpr` prints `35818 vs 35768 files; differ 0; only first 50; only second 0`; the 50 are the `.vpr` and `.map` of 25 `tests/vlibc/negative/*_src_*` fixture tests, which `pa1` could not regenerate (`$S/pa1/steps.txt`: `regen rc=1`; `$S/pa1-logs/regen.log`: "the vlibc_source_fixture self-test option reads only .../a1-wt/tests/vlibc/negative"). So 17,884 programs are byte-identical and 25 are NOT COMPARED. What settles it: the regeneration of those 25 from `a1-wt` itself (or `tools/vlrej.py`'s route for the texts) compared with `base/vpr`. The self-test files: `11382 vs 11630; differ 0; only second 248` (reproduced). The refusals' tags, lines and texts (`pa1-rej`): not re-run by me.
S2. **Some shapes of program do not finish** (fail closed: `cerastes: error: interrupted (the program was not checked)` at my 300 s limit, under load): `b2/w_vac.c` (seven read-only blocks of mixed shapes, three frozen locals, a loop, three callees), `b5/w_vacC.c` (three frozen locals: array of structures, matrix, structure with both, in a loop with lends and a row call), `cp/fl.c` (five frozen locals read in one `main`), `b2/w_keep_glob.c` (52 small functions), and, at 240 s, `b5/w_vac2a.c` (ONE loop that stores to `p->x`, `*r`, `a[i]` and two mutable globals beside four read-only blocks) and `b5/w_vac2b.c` (ONE loop with two frozen locals in its body, two outside, ten reads and lends). Every split of them finishes in 7 to 120 s and holds. Not a soundness matter; it is what a user with a few `const` tables in one function meets. `row-shapes.md` should say where the time goes.

## 3. Notes

N0. Fourteen existing VIR self-test rejection cases are re-pointed in OLDER files (`selftest_cases69.inc`: 5, `106`: 5, `105`: 4), against `common.md`'s "never into an older file"; the diff matches the orchestrator's list (`orchestrator-state.md`, 14:14Z to 14:20Z: ruled "re-pointed", joined to question 1532, "the commit waits for the owner"). Nothing to add but that the owner's answer is what releases the commit (invariant 1).
N1. A callee that keeps a share of a `const` array's cell inside a LOOP is reported as `internal check: an automatic permission invariant of this loop ... (cerastes bug: Loop invariant ... might not be preserved` with exit 3 (`b4/w_lend.c:32`, a `const struct P T[3]`). The base binary says the same for the one-dimensional `const int K[3]` of record 0075 (`b5/w_loopkeep1d.c`, both binaries): older than this commit, fail closed, but a user's error printed as our bug.
N2. A function other than `main` that stores through `*Q[i]` needs `owns(x)` in its contract for the target (`b2/w_ptr.c:8,16`: `permission`); in `main` the stores go through and aliasing is seen (`pa/pa1.c`, `pa6`, `pa7`, `pa8`: two cells with one target, `x == 1` after `*Q[0] = 1; *Q[1] = 2` fails).
N3. C accepts `case M[0][1]:` and `case M[1][0] + 10:` over a `const` matrix (`b3/fold_vals.c`, the hook); gcc refuses such a program, clang compiles it (il-evidence, surprise 4). The value is the block's cell.
N4. Question 1616's stated gap (a dropped constant with a position and no call mark) reaches the new cells as it reaches every constant; `null_as_written` answers true for a constant without an expression and `written_zero` is `return true` in this tree (encode.cpp, a1-wt lines 20544 and 20623). Known, older, not counted.
N5. `fn/f*.c`: my callbacks had contracts, so the tables fail `function-type` at their declaration; those eleven probes show a refusal, not the callback cells' rows. Callback cells are NOT attacked by this audit.

## 4. What was attacked and held

"ok-fails" below: every line that must fail has its error, in a full run (EDG, encoder, lowering, Silicon) of the frozen `a1` binary through `tools/memrun`.

- **Pointer cells, attack-first (question 2018).** Refused at the element, C++: a `constexpr` function's result, a copied `constexpr` structure (`w2 = w1`, refused at `w1`), `w1.q` as an element, a named `const` pointer so computed, a variable template, an element structure copied by name, a default member initializer, a conditional in a matrix cell, automatic and `static` locals (`p/n1..n9.cpp`); an enumerator, a `const int`, a static data member, a type trait, `__builtin_constant_p`, `__builtin_is_constant_evaluated` as the zero behind a cast (`p/k1..k8`); `(int *)(char)256`, `(int *)-0`, `(int *)(1 - 1)`, `(int *)1`, a comma, `1 ? &x : &y`, `&x + 1 - 1`, `&U[0]`, `U + 0`, `(int *)&U`, `&sp.y`, a pointer conversion to another pointee type (`char *`, `long`, `unsigned`, an enumeration, `bool`, a structure's first member), the address of a `const` object, of a row or of a `const` array, of another `const` pointer array, an `extern` target (`pt/p_ct1..33.c`, both modes). Accepted and right under Silicon: the decay of a mutable array, `&sp`, `&p` (a pointer to a pointer), a pointer to `const int` at a mutable target, `(int *)(void *)&x` with `(int *)(long)0` in an element structure, C's `&*&x` (`pt/p_ct5,7,8,10,19,25`: each wrong claim fails). The marker: every reader of a global's or `static` local's initializer goes through `read_global_init` (a1-wt 21883), locals through `array_initializer` (5433) and `struct_initializer` (47355); `read_struct_init_early` calls `read_global_init` (3996) [R: grep of every caller]. Third road: 170 programs (`kc/`), both `kept_constant` shapes as a matrix cell, `bool`, enumeration, element leaf, array member's cell (bool, row, structure, enumeration), pointer, in `const`, `constexpr`, `static`, automatic, `constexpr` local, plus bounds, a `sizeof` operand, an index, a `case`, a copy: all 170 refused.
- **A `const` object at `write`.** 25 spellings accepted (`const` on a typedef'd cell, row, matrix, a typedef of a typedef of a typedef, three `typeof` forms, `using`, `decltype`, `constexpr`, typedef'd structure elements, pointer, `bool` and enumeration arrays behind typedefs), as a global, a local and a `static` local: a store through a written cast to the last cell fails in every one (tally `sp`). Refused in every place and mode: a cube (direct, typedef'd cell, `constexpr`), a matrix member in an element structure (direct, typedef'd, `constexpr`), an array of structures in an element structure, a matrix of structures, `const volatile`, a `const` member (scalar, array, row, structure) of a structure that is not `const`, C23 `constexpr` (a syntax error here). Deeper members (`sx/`): a `const` structure with an array of element structures that hold arrays, a nested structure with a matrix, a pointer matrix member, arrays of structures with a `bool` array or a pointer array: 22 of 22 stores fail, global, local, `static` local and by-value parameter. A `const` local WITHOUT an initializer (C) is frozen too: seven stores `permission`, two reads `uninitialized` (`b5/w_uninit.c`); `= {}` and `= {0}` the same. One-level predicate: `is_const_array_object` has one caller, `bound_constexpr_array` (grep).
- **The freeze's exits.** 32 keeps (first, middle and last element; first and last leaf; a row's decay; an array member's decay; nine shapes) times ten exits (fall off the end, `return`, a nested block, `break`, `continue`, the body's end, `return` in a loop, `goto` out, `switch` with `break`, a conditional `return`): 320 functions, each `lifetime`, C; five of the ten also C++ (`b2/w_keep_*.c`). The exit rows carry `v_` and `d_` for every leaf (read in `out/w_keep_ret.c.c23.vpr`: the `exhale`s of both fields per leaf, then the liveness). A `case` over a frozen local's declaration is refused.
- **Stores, lends, keeps at static storage.** 31 stores through casts, every shape and depth (`b2/w_store.c`, both modes); an owning callee, `owns_range`, `strcpy`, `free`, `memset`/`memcpy` given a read-only block: refused at the encoder (`b4/x_*.c`, 14 of 16; the two whole-structure assignments through a cast pointer fail `permission` under Silicon); the same for frozen locals and parameter copies fail under Silicon (`b4/w_lown.c`, 12). Keeps of every leaf at `return`: 33 functions over globals, a `const` structure's members and parameter copies (`b2/w_kglob0..2.c`: 19 `permission`, 14 `lifetime`) and 10 over `static` locals (`b2/w_kstat.c`: `permission`), of a row (`b5/w_keeprow.c`, 8: `permission` for static storage, `lifetime` for locals, a member matrix, a parameter copy). Lends: two holders in one expression, recursion, a member place beside a block, a call after a keeping call (`b4/w_lend.c`, `b5/w_lend2.c`).
- **Vacuity.** `check(0 == 1)` fails at the end of `main`, of a holder, of a lent callee, of a row callee, behind a loop, beside two blocks of one type and a literal (`b5/w_vacA`, `B`, `C1..C4`, `D`, `w_vac2a1..a3` (a loop that stores to `p->x` beside one block of each shape), `w_vac2b1`, `w_vac2b2` (behind a loop whose body declares a frozen matrix or array of structures), `w_vac2c`, `w_vac2d`; `w_vacA` also C++). Exactly one error at the last line, with every true claim before it holding, in all 90 accepted value probes (`val/` 70, `val2/` 20).
- **Values.** Truth taken from gcc-16 `-std=c23`: every cell, read with literal indexes and with indexes held in locals, global, automatic and `static` local, C and C++: zero rest, `{0}`, `{}`, short rows, an unsized first dimension, an enumeration without 0, zero-filled `bool`, pointer rows, element structures with pointers, C objects without an initializer (zeros); `val2/`: `bool` from 2 and -1, `(enum Col)7`, `unsigned char` 255, `signed char`, `short`, `char` rows as lists, nested structures with member designators in order, element structures with a short array member. Refused: array designators, designators out of order, brace elision, rows from strings. C tentative definitions before and after the definition, a use between the two, `extern` then the definition: the definition's values (`b5/w_tent2.c`, 11). Copies of a `const` structure and of an element are copies (`cp/y*.c`); folded reads of frozen locals are right (`cp/fl2..4.c`).
- **Bounds and contracts.** Out-of-row, out-of-member and negative indexes in `ensures`, `requires`, a loop invariant and a `check`, over a matrix, an element's array member, a structure's array of structures and its matrix: 22 of 22 fail (`out-of-bounds` at the clause, `postcondition` or `invariant-preserved` for the wrong claims) (`b4/w_contract.c`). A literal index outside the array is the front end's error 175 in most places; where C lets it through, and through a pointer walk past a row, a member or an element, `b3/o_*.c`: 23 of 23 `out-of-bounds` under Silicon (C at file scope lets `M[2][0]`, `M[1][-1]`, `s.rows[0][2]`, `s.w[2]`, `T[0].a[2]`, `QQ[2][0]` reach the encoder; a pointer walk `p[3]` past a row, `p[2]` past a member array, `p[1]` past a member), and `st/r8..r11` (`out-of-bounds`, `pointer-comparison`). Folded reads in C initializers and two `case` labels give the cells' values (`b3/fold_vals.c`: one error, at the last line).
- **The row parameter.** A store through `(int *)m[1]` in a callee that only reads fails; a frozen matrix to an owning row parameter, with and without a written cast, fails `permission`; a static one is refused at the encoder; values stay after a reading call (`b2/w_rowparam.c`).
- **Part Z.** 66 forms (`z/`): accepted are the written literal (with parentheses twice, without), a concatenation, the program's object-like macro, a literal in a macro body's parentheses under `sizeof M1`, a user header's macro, escapes; each value is gcc's (`"\u00e9"` 3, `"\U0001F600"` 5, `"\1011"` 3, a redefined macro 4 then 7). Refused: `__FILE__` alone, in a macro, concatenated on either side, behind `push_macro`/`pop_macro`, through a header that redefines the name, when the name is LATER redefined to a literal that equals the path (`z/z_refile.c`), `__DATE__`, `__TIME__`, `__TIMESTAMP__`, `__BASE_FILE__`, `__VERSION__`, `__func__`, `__FUNCTION__`, `__PRETTY_FUNCTION__`, `#x`, a function-like macro, `__VA_ARGS__`, a paste, a macro of a macro, `L""`, `u8""`, a trigraph, `\e`, a line continuation, `<inttypes.h>`'s `PRId64`, a compound literal, `_Generic`.
- **The C++ bound.** An element of a matrix, a `bool` array, an enumeration array, an element structure or a pointer array in a local, file-scope or member bound: refused; of a `constexpr` typedef'd row of `int`: accepted, and that array's own initializer is judged where it is declared (`bd/`, 65 programs). `case` labels and `constexpr` scalars take the block's cell.
- **No `inhale`, `assume`, axiom or trusted method** in the three diffs (grep of the `+` lines) or in the Viper of my probes; `fz_sarr_*` has a body.

## 5. Not reached, or not determined

- `src/vir/check.cpp` (the K rules: 790 diff lines) and `selftest_cases107.inc` were not read. `lower.cpp`: `read_only_element_rows`, `held_element_groups`, `own_cell_perm`, `ro_chain_covers`, `inv_ro_element` were read in part and attacked from outside only; I did not prove the `stride * l` positions by reading `agg_array_start_rows`: the keeps of every leaf at `return` are the evidence.
- Callback cells (N5). Lists of 1,100 elements. A held cell beside a quantified chunk (session 2's case splits) beyond the loops above. `__wf` methods by reading. Question 841's header forms. The lint (round AL).
- C++ mode ran for the 70 value probes of `val/`, five of the ten exit files, `w_store`, `w_ptr`, `w_contract`, `w_lend`, `w_lown`, `w_vacA` and the C++ spellings; every other battery ran in C only.
- The programs of S2 as written (their splits held).

## 6. The tally (`$S/audit-a/tally.sh`, from the logs in `$S/audit-a/out/`)

`ok-fails`: every must-fail line of the probe has its error (`sum.py`); `refused`: an encoder or front-end refusal before Silicon. Lines marked `MISSING` or `???` are explained below the table; none is a verification.

```
val: runs=79 ok-fails=70 refused=9 verified=0 other=0
val2: runs=20 ok-fails=20 refused=0 verified=0 other=0
b2: runs=27 ok-fails=24 refused=0 verified=0 other=3
    w_keep_glob.c                      c23    ??? cerastes: error: interrupted (the program was not checked)
    w_tent.c                           c23    MISSING [18, 19, 20, 21, 22, 23, 24] <<<<<< WRONG
    w_vac.c                            c23    ??? cerastes: error: interrupted (the program was not checked)
b3: runs=24 ok-fails=24 refused=0 verified=0 other=0
b4: runs=8 ok-fails=6 refused=0 verified=0 other=2
    w_lend.c                           c23    MISSING [32] <<<<<< WRONG EXTRA overflow@15
    w_lend.c                           c++20  MISSING [32] <<<<<< WRONG EXTRA overflow@15
    w_lown.c                           c23    ok-fails EXTRA overflow@15
    w_lown.c                           c++20  ok-fails EXTRA overflow@15
    x_assign.c                         c23    ok-fails EXTRA overflow@15
    x_assign2.c                        c23    ok-fails EXTRA overflow@15
b5: runs=24 ok-fails=18 refused=0 verified=0 other=6
    w_loopkeep1d.c                     c23    ??? cerastes: error: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/audit-a/b5/w_loopkeep1d.c:5: internal check: an automatic p
    w_vac2.c                           c23    ??? /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/audit-a/one.sh: line 11: IN: command not found
    w_vac2a.c                          c23    ??? cerastes: error: interrupted (the program was not checked)
    w_vac2b.c                          c23    ??? cerastes: error: interrupted (the program was not checked)
    w_vacC.c                           c23    ??? cerastes: error: interrupted (the program was not checked)
    w_vacD.c                           c23    MISSING [31] <<<<<< WRONG EXTRA permission@26
sp: runs=55 ok-fails=55 refused=0 verified=0 other=0
sx: runs=22 ok-fails=22 refused=0 verified=0 other=0
pa: runs=12 ok-fails=12 refused=0 verified=0 other=0
pt: runs=6 ok-fails=6 refused=0 verified=0 other=0
cp: runs=13 ok-fails=12 refused=0 verified=0 other=1
    fl.c                               c23    ??? cerastes: error: interrupted (the program was not checked)
st: runs=4 ok-fails=4 refused=0 verified=0 other=0
fn: runs=11 ok-fails=11 refused=0 verified=0 other=0
    f1.c                               c23    ok-fails EXTRA function-type@7
    f10.c                              c23    ok-fails EXTRA function-type@7
    f11.c                              c23    ok-fails EXTRA function-type@7
    f2.c                               c23    ok-fails EXTRA function-type@7
    f3.c                               c23    ok-fails EXTRA function-type@7
    f4.c                               c23    ok-fails EXTRA function-type@7
    f5.c                               c23    ok-fails EXTRA function-type@7
    f6.c                               c23    ok-fails EXTRA function-type@7
    f7.c                               c23    ok-fails EXTRA function-type@7
    f8.c                               c23    ok-fails EXTRA function-type@7
    f9.c                               c23    ok-fails EXTRA function-type@7
```

- `b2/w_tent.c`, `b5/w_vacD.c` line 31: my probes' own fault (Silicon stops a path at its first failed check; `w_vacD`'s holder lacked `owns(x)`); `b5/w_tent2.c` (one check a function) holds, 11 of 11.
- `b4/w_lend.c` line 32: the error is there, as the internal check of N1 (my pattern counts `error:` only).
- `b5/w_vac2.c`: lost to my own edit of the runner script while it ran (not a tool result); its four splits ran instead.
- `interrupted`: the time-outs of S2.
- `fn/`: N5.

## 7. How to re-run

`$S/audit-a/v.sh <file>` (one end-to-end run a mode), `r.sh` (the hook), `one.sh <file> <mode> [base]`, `sum.py <dir>`; generators `gen_val.py`, `gen_val2.py`; probes in `val/ val2/ b2/ b3/ b4/ b5/ sp/ sx/ pa/ pt/ cp/ st/ fn/ kc/ z/ bd/ p/`, hook triage in each `triage.txt`, logs and Viper in `out/`. At most two verifier runs at a time, each through `tools/memrun`; for about two minutes at 17:39Z three ran (a worker started before a run had ended): I held one worker until it was two again.
