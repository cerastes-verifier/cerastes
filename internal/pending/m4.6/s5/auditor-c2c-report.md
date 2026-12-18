# Re-read C2c (soundness-auditor): Audit C2's fixes, M4.6 session 5

**Verdict: PASS. Blocking: 0.** No wrong program verified; both fixes close the instances they name. Two should-fix items and four notes.

Round: 03:12Z to 03:28Z, 2026-12-18 (16 of the 20 minutes). Snapshot `build/m4.6/s5/audit-c2c` (`refs/tmp/m4.6-s5-c2c`, `9f7591b4`), binaries `build/frozen-c2c/`; the diff read is `git diff refs/tmp/m4.6-s5-c2b HEAD -- src` (3 files, +195/-19).
Paths: `W` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, `A` = `$W/build/m4.6/s5/audit-c2c`, `D` = `$W/build/m4.6/s5/auditor-c2c` (my scratch: probes `D/p`, logs and Viper `D/out`, test logs `D/tout`, summaries `D/batch*.txt`), `P2` = `$W/build/m4.6/s5/auditor-c2/p` (Audit C2's probes).
Marks: [R] = read in code or output I produced this round; [I] = inferred.

## 1. The three decisions

**(1) The new assert rows are checks only, and are placed soundly: yes.**
- [R] The `lower.cpp` diff adds no `inhale`, `assume` or axiom (0 matches in its added lines). The emitted Viper of e04 has no `inhale` at all.
- [R] Each site emits three statements (`A/src/vir/lower.cpp:24048-24066` at a return, `:17682-17723` at a call): two `assert forall k ... acc(loc(GB_K(), k).v_t | .d_t, write / 2)` and `assert perm(lvloc(GB_K()).lv) >= (write / 2)`. Seen in `D/out/e04_lend_nonmain_noreturn.c.vpr` (method `f_f__1`, before `goto l_end`) and `D/out/c15_lend_noreturn_share.c.vpr:107-109`, `:146-148`.
- [I] Neither row can fail a function that verified before. The return rows restate the holder's own `ensures` rows, which Silicon checks on the same path with nothing added between. The call rows restate the callee's `requires` rows, checked at the same call. The entry gets no return rows (`:24044`).
- [R] Positives still verify: a return inside a loop (a01), a holder called in a conditional and a short-circuit (a02), a lend given back then a holder call and a return (a03), recursion and a loop of holder calls (a08), `back(K) + first(0)` and `first(back(K))` in one expression (b03), a holder call before a keep (b01, b02), a keep of K then a holder of J only (a09), a provably dead holder call after a keep (a07).
- [R] Nothing new verifies: false claims fail in a05, a11, a12, a15, b04, m10.
- [R] Where the share is really missing the error is the mapped `permission`: a keep on one branch then a return (a04, L7), end of a `void` body (a13, L11, the closing brace), a `static const` local (a14), a holder call in a branch after a keep (a06), two arrays (a10).
- [R] Spot-check of C2 tests on the freeze, default mode: 24 of 24 match their `expect:` lines (15 must-verify, 9 negative; `D/chk.py D/tout D/sel3.txt`). The three must-verify tests Audit C2 reported failing (`const_array_range_arg.c`, `_two_sites.c`, `_local_range.c`) verify at this snapshot.

**(2) e04 and c15 are mapped; c01 stays exit 3: yes.** [R]
- `P2/e04_lend_nonmain_noreturn.c`: exit 1, `:6: error: permission: `f` does not give back the share of the read-only array `K` it holds (record 0075 item 9)` (plus the probe's own `overflow` at L7).
- `P2/c15_lend_noreturn_share.c`: exit 1, `:7: error: permission: the call of `first` needs the share of the read-only array `K` that `main` holds, but a callee may have kept part of it (record 0075 item 9)`.
- `P2/c01_lend_local_holder.c`: exit 3, "Silicon's own check of the precondition of `sum`", as listed. With K passed by name the row is mapped (`tests/memory/negative/const_array_range_arg_lend_conflict.c`, `permission` at L25).

**(3) The address-taken pointer local is refused by the encoder at its line; the default-argument refusals keep their tags and lines: yes.** [R]
- `P2/m01_addr_taken_init.c` and `m02_addr_taken_assign.c`: exit 2, `line 4: error #cerastes-unsupported_expression: a pointer local whose address is taken, tied to the `const` array `K` ...` (`A/src/backend/encode.cpp:5490-5504`).
- Same refusal for `&K[1]` as the value (m04), an assignment in a branch before the address is taken (m06, at the assignment's line 8), a comma expression (m13), a `static const` local array (m07), a C++ reference binding (m11) and a lambda capture by reference (m15).
- Not refused, correctly: another local's address taken (m14 verifies a true claim), `sizeof(&p)` (m08 verifies a true claim), no address taken (m09 verifies, m10's false claim fails).
- `check.cpp` is not in the diff, so the K2 backstop Audit C2 saw is still behind the new refusal [I].
- The six `lit_reject_defarg_*.cpp` tests match their `expect:` lines: `cerastes-string` at the default's line for `_string` (L21), `_call` (L15), `_range`, `_offset`, `_beside_written` (L8); `cerastes-unsupported_expression` at L8 for `_decl` (its site's tag, as its `expect:` line says). `lit_defarg_explicit.cpp` verifies.
- The depth counter is restored after a default: a written literal after a call that used an `int` default is accepted and its false claim fails (q03); two defaults in one call, the second `id("abc")`, are refused `cerastes-string` at L5 (q02).
- The two message texts: `P2/d13_ptr_global_init.c` now says M8; `P2/n07_self_init.cpp` is refused (exit 2).

## 2. Issues

**1. should fix: a callee that keeps its share inside a loop still ends in exit 3.** Fail closed. Same class as Audit C2 issue 3; this fix covers returns and calls, not a loop's back edge.
- `D/p/a16_keep_in_loop.c:7` (in `main`) and `D/p/b06_keep_in_loop_holder.c:7` (in a holder): "internal check: an automatic permission invariant of this loop (decision 0038 item 3) (cerastes bug: Loop invariant (forall k ... acc(loc(GB_K__0(), k).v_int, write / 2)) might not be preserved".
- The literal twin does the same (`D/p/b09_lit_keep_in_loop.c:4`), so the class is C1's.
- It needs the same three rows at the end of a loop body of a holder, or a listing beside c01.

**2. should fix: the two new rows and the new refusal have no C test in the snapshot** (invariant 2).
- No `const_array_*` test in `A/tests` holds e04's or c15's shape: the only tests whose text matches either message are `lit_*` and older ones. The self-test has both (`ro_holder_keeps`, `ro_call_after_keep`, each with a verifying twin; `A/src/viper/selftest_cases69.inc:911-951`).
- No test ties a pointer local to K and takes its address. `negative/const_array_reject_store_pointer.c` is the store form (`*pp = K`).
- I checked the worktree's `tests/memory` by file name only (nothing named for a keep or an address taken).
- Ready shapes: `P2/e04`, `P2/c15`, `D/p/a04`, `D/p/a13`, `P2/m01`, `P2/m02`, `D/p/m11_ref.cpp`.

Notes:

**3. note: a default argument `= K` is refused with a global initializer's text.** `D/p/q01_defarg_K.cpp:4`: "the address of the `const` array `K` as the initial value of a global or `static` pointer, or as an element's or a member's". Right line, fail closed; the text does not name a default argument.

**4. note: `K + 1` as the tied value is refused as pointer arithmetic before the address-taken rule** (`D/p/m03_offset_init.c`). Fail closed.

**5. note: a `static` pointer local assigned K** is refused by the older site rule, not the new one (`D/p/b05_static_ptr_assign.c:7`). Fail closed.

**6. note: il-analyst-c5 reports that `scripts/lint_viper.py` rejects the new asserts.** I did not run the lint.

## 3. Reproduced, and not

Reproduced [R]: every result above, each from a run of `A/build/frozen-c2c/cerastes verify` this round, two at a time: 49 probe files (42 of mine in `D/p`, 7 of Audit C2's) and 31 test files (24 `const_array_*`, the 7 default-argument files).

Not run:
- `cerastes-vir-selftest` and Silicon on the `ro_*` cases: il-analyst-c5's "4588 / 1276, 0 problems" and "52 PASS" are not reproduced.
- The other 121 `const_array_*` tests, and every test in C++20 mode. A `run_tests.py` on `run-c2c` was running the same binary during my round; I did not read its results.
- No comparison against `frozen/c2b` output: "verified before" rests on the `expect:` lines and on the argument in (1).
- The lint, `scripts/`, `doc/`, `internal/`.
- `b07`/`b08` (a holder call in a `while` condition) and `m16` (the address of a parameter's copy) tell nothing: my own claims were unprovable, each fails with `check`.
- The self-naming initializer hunk (`encode.cpp:18549-18559`): read, and n07 refused; no other form probed.

## 4. Processes
I stopped my first test batch at 03:21Z (the machine's load was 38, and it would not have finished in the box): `xargs` and the two `timeout` groups killed, two tests logged `rc=124` and were not counted. None of mine is left (`ps` at 03:27Z). I edited no repository file; everything I wrote is under `build/m4.6/s5/auditor-c2c/`.
