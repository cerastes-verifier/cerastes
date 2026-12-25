# Audit B (Fable): Parts B1 and B2 once more, and the three small pieces

**Verdict: no blocking item.** I found no program that `cerastes verify` calls verified and that is wrong, in B1, in B2 or through `AddressFlow`, `symbol_is_name` or `unit_occurrences`. One should-fix item, fail closed and outside the audited diffs: a correct eight-line program ends in an internal check (exit 3). Four notes.

- Audited: the code at `ddb338ea` (checkout `S/base-wt`, binary `S/frozen/base/cerastes`, corpus `S/base/vpr`); the diffs of `5b447159`, `1e33b45f`, `5e4801d9`, `c7b33450` read for the functions named below.
- Time: 23:24Z to 00:06Z, 42 of the 120 minutes. I stopped because the last three rounds of attack found nothing new, not because time ran out.
- Marks: [R] read in code or in output I produced this session; [I] inferred.
- Paths: `S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8`, `A` = `S/audit-b` (probes `A/p`, outputs `A/out/<name>.<std>.txt`, kept Viper `A/vpr`, driver `A/run.sh`, the run log `A/runs.log`).
- Order of work, as the briefing asked: the record and the code first, my own probes next, the session 7 reports (`auditor-report-1.md`, `-4.md`) only after that.

## Blocking

None.

## Should fix

**S1. Two results of a declared-only function and one call that lends liveness: an internal check, exit 3, on a correct program.** Not in B1, B2 or Part S2 as far as I can tell [I]; I met it while probing `AddressFlow` and narrowed it. Fail closed.

`A/p/ie11_two_gets_no_static.c`:
```c
#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void where(void)
{
  int* g = get();
  int* h = get();
  give(g);
  (void)h;
}
```
Output [R], exit 3:
```
cerastes: error: ie11_two_gets_no_static.c:10: internal check: Silicon's own check of the precondition of `give` (cerastes bug: The precondition of method f_give__2 might not hold. There might be insufficient permission to access lvloc(block_of(v_g__0)).lv (program.vpr@51.3--51.58))
ie11_two_gets_no_static.c:10: error: permission: calls `give`, which needs `g` to point to a live object
```
- The same with a callee that owns the cell, `void set(int* p)` with `cerastes_owns(*p)` on both sides (`A/p/ie16_two_gets_owns_call.c`): internal check at the call of `set`, exit 3 [R].
- The same beside a handed-out `static` local, where the two results are `get()` and a private `cfg()` that returns `&s` (`ie08`, `ie09`, `ie12`, and `af12`/`ie07`, where it follows a real `check` error) [R].
- Verify, as they should [R]: one result (`ie01` to `ie03`), two parameters with `owns` (`ie14`), two `malloc` blocks (`ie15`), `get` declared and not called (`ie10`), the two results in two functions (`ie13`).
- Cause, read in `A/vpr/ie11_two_gets_no_static.c.c23.vpr` lines 40 to 52 [R] and reasoned from there [I]: the call lends `perm(lvloc(block_of(v_g__0)).lv) / 2`. Nothing says that the two results lie in different blocks, so `perm` counts both liveness chunks where they may be one cell, and Silicon cannot take that amount from one chunk. Every explicit row before the call passes (`perm(..) >= perm(..) / 2`), so Silicon's own check of the callee's `requires` is the first failure. Parameters get a case split on their liveness cells (record 0038 item 3) and verify.
- Its nearest relative that I found is `tests/memory/result_live_given_same.c` (record 0052 item 2, an earlier audit's B3: "the call that used to exit 3 verifies"), which is one result beside a global, not two results [R: its header].
- Not determined: whether it predates M4.7, and whether a record lists it as a limit. A run of `ie11` on a build of `main` settles the first (I have no older binary in `S` and did not touch the main checkout); I found no test that pins it (`grep` of `tests/` for the internal text finds only the `lit_equal3_*` files).

## Notes

1. **The framing row at the back edge can never fail first** [R: `S/base/vpr/tests/memory/pred_addr_loop_build.c.c23.vpr` lines 308 and 309; the same order in `pred_place_loop_pop.c.c23.vpr`]. Record 0038 item 4's row (`perm(x.v) >= kv`) stands right before it, and `kv > none` was shown at the entry. So item 23's "the same rows as before the loop" has a must-fail test for the entry row only (`pred_addr_loop_refold_kept_cell.c`, `pred_place_loop_pop_kept_cell.c`: both report the framing text, rerun [R]). Harmless. The mutation lane should list its mutant as one that no program kills; I did not read the lane's list (not determined).
2. **`AddressFlow`'s vlibc clause rests on what vlibc holds today.** `vir.cpp:5248` skips every argument of a `vlibc_routine` whose result is no pointer or is not used. That is right for the twelve routines with a contract in `third_party/vlibc/include/vlibc/{stdlib,string}.h` [R: none has a `T **` parameter or keeps state]. A later routine such as `strtol(s, &end, 10)` (an address inside the first argument written through the second) or `strtok` would be a miss, and no test would say so: the mark alone decides. A sentence at the clause, or a rule of `check.cpp` that refuses the mark on a routine with a pointer-to-pointer parameter, would close it.
3. **`unit_occurrences` and `owed_below`** (`lint_viper.py:21582` to `21640`), read only, no mutated Viper run. Fail closed by construction [R]: a guard is added to a unit's condition only where Viper really evaluates under it (`&&` prefix, negated `||` prefix, `==>` left side, `?:` condition); a node kind the walk does not enter leaves the unit without an occurrence, and `ghost_getter_units` then reports it (`not mine`); `owed_below` only decides whether an `assert` line is an accepted shape. One thing I did not check: that `_canon_print` never prints two different conditions as one text (the cover test is a subset test over those texts).
4. **`symbol_is_name`** (`encode.cpp:34577`, `34591`) agrees with the Itanium rules of g++ and clang as I know them [I: no compiler run]: C, every function or variable with linkage; C++, C linkage, a non-member function with internal linkage (wider than clang, as its comment says), a variable of the global namespace with external linkage. Probes `sn01` to `sn13` [R]: `extern int __foo;` is refused at file scope and at block scope in C23 and C++20, a block-scope `void __bar(void);` in C, `int _Z3foov;` at global scope in C++; `namespace N { int _Z3foov; }` and a C++ `static int __priv` verify, and both are mangled by both compilers [I].

## What I attacked and found sound

**B1 and B2** (33 loop programs of mine, 38 `check(1 == 2)` variants, 8 reruns in C++20):
- No `inhale`, `assume` or new axiom in any `pred_addr_loop_*` or `pred_place_loop_*` file of the corpus, negatives included; the four `Block` axioms carry their tags [R: `grep` over `S/base/vpr/tests/memory`]. So the proof rests on Viper's own loop and call rules, and the questions left are whether the C program is read right and whether a state is vacuous.
- **Stale values** [R]: after the loop (`lp17`), after a `break` (`lp22`), at a `continue` (`lp23`), at the entry (`lp26`), at a `return` in the loop against `*n == cerastes_old(*n)` (`lp27`), after the loop for `*n` (`lp18`), `cerastes_old_value` after a `push` before the loop (`lp40`), an assignment and a read of the local in one expression (`lp21`), a label and a `goto` past the statement whose copy is read (`lp36`). Each wrong program fails at the right line.
- **A call in a `for` step** over the local or over `*n` (`lp01`, `lp03`, `lp29`), where item 17's and item 20's copies have no statement to stand before: refused (`unsupported_expression`) [R].
- **Jumps** [R]: a `goto` into the loop (`lp06`), a `case` label in the loop body (`lp35`), a backward `goto` (`lp24`) are refused; `do ... while (0)` with a `break` (`lp25`) is read as straight-line code and the false check fails.
- **A loop that does not name the cell** [R]: the list consumed through `cur = head` or `cur = *n` is caught after the loop (`lp16`, `lp28`: `lifetime` at the read of the dangling `*n`); an inner loop that frees the outer loop's list fails at the outer back edge (`lp15`); an inner loop that passes `&x` without the instance is refused (`lp34`).
- **Exits** [R]: a `return` and a `continue` with the list freed (`lp07`, `lp19`) fail `permission`; a `return` from the inner of two loops lands with both frames (`lp32`: not vacuous; `lp33`: the leak is reported).
- **Counts** [R]: the cell's value and a plain holder as one non-null pointer fail the counted row (`lp20`). An instance that an ordinary loop makes and drops is a `leak` (`lp30`, `lp31`).
- **The checks C asks for at an argument beside the list** [R]: a `long` and an `unsigned` that do not fit in `int` are `conversion` (`lp41`, `lp42`), `big + 1` is `overflow` (`lp43`), in a loop and outside one.
- **Forms of the clause** [R]: an instance under `||` in the invariant (`lp38`) and under a guard in the `requires` (`lp39`) are refused.
- **Vacuity** [R]: `CERASTES_CHECK(1 == 2)` as the first statement of each loop body and right after each loop of 13 positive tests (38 files, `A/vac.py`): all 38 reported, each at the inserted line (checked by script).
- **The code** [R]: `predicate_loop_by_ref` decides "framed" by `collect_local_uses`, and a miss there can only fail closed: a cell left in the frame gives the loop no permission. The one direction that could be unsound is a carried cell that keeps its value while the loop writes it; `writes_in` (`lower.cpp:26857`) covers an assignment to the cell, a store through a pointer of its field and every call whose `requires` owns a cell of that field, which is every way a by-reference local or `*n` is written.
- I agree with the session 7 note that soundness does not rest on "the function assigns `n` nowhere" [I]: the written `owns(*n)` has its own entry rows over `v_n` (`perm == write`), whatever `v_n` is.

**`AddressFlow`** (`vir.cpp:5126` to `5460`, read in full; 39 files):
- Every node kind that is not named lets its operands out (the `default` branch), and no leaf kind that can hold such an address returns "none": a `Formal` stands in contracts only, a read of a parameter is a `Local` of its copy, a structure local is always a cell, so a store into one leaves [R].
- Refused, each at the `static` local's declaration unless said otherwise [R]: `?:` over a keeper (`af06`), `p++` and a comma (`af16`), pointer arithmetic (`af07`), a member address (`af19`), an array of pointers (`af05`), a structure by value through a private function (`af04`), a compound literal (`af14`), a returned structure (`af15`), a second `static` local by assignment and by initializer (`af08`, `af30` to `af32`), a `for` step (`af09`), a `switch` (`af10`), `goto` and `do` (`af13`), private mutual recursion (`af11`), a private result through a second private function (`af17`), C's `assert` (`af18`), a private function that is converted or stored in a structure (`af36`, `af37`), a private identity function used for both pointers (`af34`).
- The give-back side [R]: through a function type's `ensures` (`af20`), a `reads` output (`af22`), a structure result (`af24`): refused. An output behind an out-parameter (`af23`) and a predicate instance in a declared-only function's contract (`af27`) are refused by older rules, so neither can bring the address back.
- C++ [R]: a reference, a member function and a lambda are not supported at all (`af01` to `af03`), so `this` and captures are no route today.
- `definition_runs` is set only where a body is (`encode.cpp:14609`, `46524`) and `check.cpp:6153` refuses it elsewhere, so a declared-only `pure` function does not pass the `pure` clause [R].
- Verified, and right by the rule [R]: `static int s; give(&s);` with no function that gives anything back (`ie05`).

## Claims of others that I reproduced

- The corpus file of `tests/memory/pred_place_loop_pop.c` verifies with the frozen binary [R].
- Five must-fail tests of the new rows report at their rows: `pred_addr_loop_refold_kept_cell.c`, `pred_place_loop_pop_kept_cell.c`, `pred_place_loop_entry_live_lent.c`, `pred_place_loop_back_live_lent.c`, `pred_place_loop_entry_shared.c` [R].
- "No `inhale`, no axiom" of item 23 [R, above].
- The lint of `S/base-wt` over the 82 Viper files my probes left: clean [R] (`CERASTES_JOBS=1`, `python3 -B`).
- The lint's mutation battery, the fifteen `ref-*` classes of item 23 (`lint_mutate.py --scope contracts --max-per-class 2 --jobs 1`) over seven corpus files in C23 (`pred_addr_loop_{build,filter,nested}`, `pred_place_loop_{pop,fill,two_places,unnamed}`): 152 mutants, none lints clean, 0 regressions [R: `A/lint-mutate.txt`, 115 s]. A sample, not the whole lane: 7 of the 25 positive files, two mutants per class and file.
  The battery's first line says `rows present 365, attributed to a method 351  ** 14 ROWS NOT READ: the battery misses them **`. Two rows per file, which fits the `requires` and `ensures` of each file's `pg_` function [I]; whether that line is the known baseline of this scope is not determined (the lint-owner knows).

## Not reproduced, not reached

- "No existing program changes its Viper" (both commits): not reproduced; there is no binary from before B1 in `S`.
- The lint's own diffs for B1 and B2 (about 500 lines): I read the first 90 changed lines of B1's and judged nothing from the text; `loop_cell`, `lint_loop_cell_rows` and `cell_read_view` are covered only by the battery's sample above. The self-test cases 95 and 96: not read.
- Native runs: none. No attack program of mine verified; the 13 runs that verified are one corpus test and twelve small correct programs (`ie*`, `sn12`, `sn13`).
- C++20: ten reruns only, same verdicts as C23.
- `--strict-init`, `--strict-owner`; a tree predicate beside a framed cell; a mutated Viper file against `unit_occurrences`.
- `af35` and `af38` (a private function's designator cast to `void *` or to an integer) stopped at an older refusal of the parameter type or of the constant, so the cast itself was not reached.

## Runs

164 `cerastes verify` runs, all through `S/tools/memrun`, at most 5 at a time: 95 reached Silicon (13 verified, 75 with an error, 7 exit 3, all seven being S1), 58 were refused by the reader before it, and 11 were reruns of a corrected probe. One lint run and one run of the lint's mutation battery (one job each), no build, no direct Silicon run. No process of mine is left. I wrote only under `S/audit-b`.
