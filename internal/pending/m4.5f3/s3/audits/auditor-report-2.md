# Audit G (M4.5f3 session 3): ghost locals, ghost assignments, item 17: auditor report 2

Snapshot `e5bc352e` (refs/tmp/f3-s3-snap-g1) against Commit 4 `6cbd327f`, read and run in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit. Binaries: frozen g1 (sha256 prefixes cerastes e963c6bd1de5, cerastes-fe 82e383db91cf, checked). The lint is not covered (scope note). Read-only, about 90 minutes. At most 4 verifier runs at a time, always through `xargs -P`. Nothing is left running. Probes and outputs are in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s3/audit-g/: `v.sh <file> [c23|c++20]` reruns any probe through `cerastes verify`, `out_*.txt` holds each result and `vpr/` holds the emitted Viper.

## Verdict

**1 blocking, 1 should-fix, 5 notes.**

- **Blocking.** Programs with ghost code verify while the program that gcc and clang build (every ghost attribute erased) fails its `ensures`. The cause is preprocessor state changed by tokens inside a `CERASTES_GHOST(...)` argument: `__COUNTER__`, and `_Pragma("push_macro")` / `_Pragma("pop_macro")`. The same channel already existed for every annotation macro (`CERASTES_CHECK` verifies the same way on the frozen Part E build). Part G opens it for ghost code, and record 0074 item 18 (i) does not list it among the channels it closes.
- **Nothing else I found breaks item 18 (i).** That covers names, shadowing, places, effects, loops, jumps, item 17 and the sweeps, in C23 and C++20.

[R] = I read it in code or saw it in output I produced. [I] = inferred.

## Findings

1. **blocking: the preprocessor channel (item 18 (i)).** Location: include/cerastes.h:218-222. Under cerastes the argument of `CERASTES_GHOST` is expanded inside the attribute. For any other compiler the macro is empty, so its argument is never expanded.
   - **`__COUNTER__`** (probe `audit-g/m01_counter_ghost.c`):
     ```c
     int f(void) CERASTES_ENSURES(r, r == 1)
     { CERASTES_GHOST(int g = __COUNTER__); int x = __COUNTER__; return x; }
     ```
     - `cerastes verify`: **verified** in both c23 and c++20 [R].
     - Natively, gcc-16, clang-21, g++-16 and clang++-21 (`-Wall -Wextra -Wpedantic -U__CERASTES__`) compile it silently and `f()` returns **0** [R]. So a native-ok test of this shape would pass.
     - Control `m06_counter_twice.c` (no `__COUNTER__` in the ghost): both give 0 [R].
   - **`_Pragma("push_macro")` / `pop_macro`** (probe `audit-g/m07_push_pop_ghost.c`):
     ```c
     #define N 1
     ... CERASTES_GHOST(int g = 0 _Pragma("push_macro(\"N\")"));
     #undef N
     #define N 2
     CERASTES_GHOST(int h = 0 _Pragma("pop_macro(\"N\")"));
     return N;   // ensures r == 1
     ```
     - `cerastes verify`: **verified** [R].
     - gcc-16 and clang-21: `f()` returns **2** [R].
   - **The channel predates Part G.**
     - `m02_counter_check.c` and `m08_push_pop_check.c` (the same programs written with `CERASTES_CHECK`) verify on frozen g1 and also on **frozen/e** [R]. Natively they return 0 and 2 [R].
     - So the hole covers every annotation macro, not just ghost.
     - Part E refused every ghost form; Part G now accepts these.
   - **`_Pragma("pack(push, 1)")`** inside a ghost value reaches the front end too: later structs come out packed (`m04_pragma_pack_ghost.c`). Here the run is refused only by the unrelated "struct laid out by packing" refusal [R].
   - **Not determined:** `_Pragma("once")` and other stateful pragmas. A probe per pragma would settle it.
   - **Fix (my suggestion):** refuse `__COUNTER__` and every `_Pragma` that is expanded inside the argument of a registered cerastes attribute. Options:
     - a fork rule, since EDG knows when it is scanning a registered attribute's argument; or
     - a driver token scan of the verified files.
   - Then add the four probes as must-fail pins (ghost and `check`, C23 and C++20), and add the preprocessor to the record's list of channels (item 18 (i), "restated").
   - Severity: blocking, because the verdict is wrong. The owner may rule that the `check` half belongs to an earlier milestone, but the ghost half is this diff's.

2. **should fix: the automatic `sq_in` loop invariant has no test (invariant 2).** Location: src/vir/lower.cpp, around line 26910 in the snapshot (the new `v.type.is_seq()` branch that writes `invariant sq_in(v, lo, hi)` for a sequence ghost local a loop assigns).
   - No test in the diff relies on it. `ghost_seq_in_loop.c` and `memory/ghost_loop_prefix.c` never use the element range after the havoc.
   - Probe `audit-g/i01_seq_range_after_loop.c` does rely on it: a `cerastes_seq(signed char)` ghost kept by a loop, then passed to a `pure` function after the loop. Its implied-`requires` row `assert sq_in(v_s__2, (-128), 127)` (vpr line 76) is provable only from the automatic invariant (vpr line 66). It verifies [R].
   - Suggested pins:
     - **must-verify:** that probe (or the same shape);
     - **must-fail twin:** the same loop appending `cerastes_seq_of(signed char, 200)`, which fails at the `conversion` row of `_of`.
   - Without a test that relies on it, dropping or narrowing the invariant fails nothing [I]. It is only a false-alarm risk, not a soundness one: the invariant is checked, never assumed.

3. **note: the jump rule (item 15) is enforced only by decision 0012's refusals.** The lowering sets no init flag for a ghost local (lower.cpp `ghost_stmt` comment). It relies on two refusals: `goto_problems` and the switch-body rule, each with `GhostDecl` counted as an initialized declaration.
   - Every jump I tried is refused before encoding [R]:
     - `goto` past the declaration in the same block (the pin);
     - `goto` into a nested block past it (`p03_goto_nested.c`: "jumps into a block");
     - a Duff-style `case` inside a nested block (`p02_duff_case.c`);
     - a backward `goto` over a ghost assignment (`r02_backward_goto.c`).
   - The goto and switch pins were corrected (question 160) from `check` to the refusal. The record allows that ("refused or a failure"). As the test-mutator says, no test reaches an uninitialized-ghost read in the encoder; none can while these refusals stand [I].

4. **note: the first-run corrections (question 160).**
   - Corrections 1 and 2 (goto, switch) follow from record 0074 item 15's "refused or a failure".
   - Corrections 3 and 5 are EDG errors that fire before the back end.
   - Correction 4 (`ghost_reject_throw.cpp`, `ghost` to `annotation_side_effect`) is a tag the build decided: item 15 says only "`throw` ... is refused", while the pre-registered line had `ghost`. The refusal is real (the scan as a `check`), so no soundness issue.
   - Correction 6 changed test code (`(void)p;`), not an `expect:` line. The `permission @ L68` expectation is unchanged.
   - Separately from the corrections, I ran the `not_held` shapes myself (`q01`, `q02`, `q04`, `q05`). Each gives the `permission` row "this ghost statement calls `node_values(a)` without holding `nodes(a)`" at the ghost line [R].

5. **note: Audit E's SF1, SF2 and N4 are closed.**
   - SF1: pinned by `ghost_reject_header_pragma.c`, with a local (L5) and a statement (L6) in a `#pragma GCC system_header` header. Only route 1 reaches it [R: read].
   - SF2: pinned by `ghost_reject_stmt_expr.c` (initializer, `sizeof`, array bound, `static` initializer), `ghost_reject_case_label.c`, `ghost_reject_generic_typeof.c`, `ghost_reject_decltype.cpp` and `ghost_reject_if_constexpr.cpp` (both branches).
   - N4: a ghost local in a contract's statement expression, or in a file-scope `_Static_assert`, now gets the "place" text, not the "global" one (`n01`, `n02`) [R].
   - The **selected** branch of `if constexpr (true)` is refused too (`f03_ifconstexpr_selected.cpp`). That is narrower than item 13 (b), fail-closed, and has no pin [R].

6. **note: placement is checked only by step 1.** `ghost_marked_statement` (encode.cpp) does not check the statement's parent; step 1's `ghost_home` does, and `ghost_home` accepts a compiler-generated block.
   - The one case that reaches it, an unbraced body through a label (`if (x) L1: CERASTES_GHOST(g = 1);`, `p01`), is stopped by EDG's #3621 [R].
   - So are `do`, `for` and `switch` with an unbraced ghost body (`p01c`) [R].
   - If the fork's #3621 ever narrows, the encoder has no second net [I].

7. **note: item 17 behaves as designed.**
   - The guard in the emitted Viper is `(perm(P_nodes__1(a)) > none) ? pg_node_values__0(a) : sq_empty()`, preceded by `assert perm(P_nodes__1(a)) > none`. The getter's precondition is `acc(P_nodes__1(p), wildcard)`, so Viper's own check holds under the guard (`vpr/q06_ghost_snapshot_ok.c.c23.vpr`) [R].
   - Results [R]:
     - held on one path only (`q01`, c23 and c++20): `permission`;
     - after the instance is disposed (`q02`): `permission`;
     - over an unheld pointer (`q04`): `permission`;
     - aliased on one path (`q05`): `permission`;
     - the instance unfolded, written and refolded between the snapshot and a `check`: the snapshot does not follow (`q03`: `check` fails; `q06` verifies the length and the new element);
     - a ghost getter assignment in a loop whose invariant does not state it: havocked (`q07`: `check` fails).
   - `cerastes_old_value` of a getter in a `check` or a ghost value is refused (M8, `q08` to `q11`), so the guard is never evaluated in the wrong state [R].
   - No `inhale` or `assume` appears in any `.vpr` this audit emitted [R: grep over `audit-g/vpr/`].

## The attack list (all [R], c23 unless marked)

- **A ghost name in real code** gives EDG #3628. Example: a ghost `y` shadowing a real `y`, then `x = y` (`p08`).
- **Real names over ghost ones are kept apart.**
  - A real local shadowing a ghost one in a nested block: the `check`s on both are right (`p09`). The wrong value fails (`p09b`).
  - A ghost in a loop body shadowing a real outer `g` (`p09c`): both verify with the right values.
  - A ghost initializer naming itself (`int x = x + 1`) is refused ("used in its own initializer", `p21`).
- **Effects** are refused:
  - a comma with an assignment in a ghost value (`p06`): `annotation_side_effect`;
  - `new` in C++ (`r05`): `annotation_side_effect`;
  - a lambda in a ghost initializer that writes a real local (`p07`, C++): EDG #3617;
  - `cleanup` in both spellings (`p04`, `p04b`): `ghost`, "a ghost declaration carries no attribute";
  - `sizeof` of a VLA with `n++` and `typeof` of one (`p05`, `p05b`): refused (`enk_sizeof`);
  - a ghost in a lambda body (`s04`): EDG #3622.
- **Rows** appear at the ghost line:
  - `10 / x`: `division-by-zero`;
  - `1 << y`: both `shift` rows;
  - `u - 1U`: `overflow`;
  - `(int)4000000000U`: `conversion` (each in `r01` to `r01e`; a later row is hidden only by an earlier constant failure, which makes the path infeasible);
  - an uninitialized real read: `uninitialized` (`r04`).
- **Loop havoc** works:
  - a nested inner loop (`p10`), a `do` loop (`p11`), a `switch` in a loop (`p12`), and an assignment before a `break` (`p13`) each fail their invariant or `check` as they should;
  - the automatic invariants are present (`int` range, `sq_in(v, -128, 127)` for `signed char`);
  - an element out of range fails a `check` (`p15`).
- **Accepted, and verify correctly:** a compound literal (folded to its constant, `p16`), a parenthesized left side `(g) = 1` (`p17`), C23 `auto` (`p20`).
- **Sweeps** behave as described:
  - user-header functions are encoded, called or not, and their ghost code is read (`s01`, `s01b`);
  - member functions, constructors and destructors: `ghost` "does not read" beside the M7 refusal (`s02`, `s05`);
  - an unused `static` function is encoded (`s03`); so is `main` (`s06`);
  - a non-verify run: "ghost code is read only by `cerastes verify`" (`s07`).
- **Quantifiers:** a ghost local as the count argument of `cerastes_forall` is refused with `ghost` (`f01`, the position the test-mutator said had no pin). A quantifier in a ghost value is refused (`f02`).
- **C++ class types:** a C++ conversion operator in a ghost value is refused (struct with members, M7, plus the sweep: `r06`). The friend-injection stateful-template channel is refused because class templates and templates are refused (`m03`, `m03b`).
- **The encoder stops before Silicon:** `verify_encode` returns when `reported_count() != 0` after `enc.run` (encode.cpp, around line 38599), and `sweep_unread_ghost_code` is the last call of `Encoder::run` [R: read].

## Claims I reproduced, and claims I could not

**Reproduced [R]:**
- The binary hashes match frozen g1.
- Every behaviour above, from my own runs.
- The corrected expectations of `ghost_goto_past_local.c` and `ghost_switch_past_local.c`: the jump forms are refused with `unsupported_statement` (my own variants `p02`, `p03`).
- The item 17 `permission` text and position.
- encoding.md's statements on the reader's acceptance rules, the "own initializer" refusal, the `forall` refusal, and the place and system texts.

**Not reproduced:**
- The first run's 432 + 43 passes. I read the report only; I did not run `run_tests.py`.
- The reverse sweep's private-build test (encoding.md: "the marking of ghost values switched off in a private build"). No program EDG accepts reaches `check_ghost_references`, so its correctness is **not determined** by me.
- The VIR self-test cases (`selftest_cases63.inc`, 741 lines).
- The mutation lane.
- The lint (out of scope).
