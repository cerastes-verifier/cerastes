# Audit C2 (soundness-auditor): M4.6 session 5, Part C2 (`const` arrays, record 0075 item 11)

**Verdict: PASS. Blocking: 0.** No wrong program verified in 193 probes, the 145 `const_array_*` tests in both modes, or the code I read.
Six should-fix items and four notes follow. The largest: the lint has no read-only rows at this snapshot (issue 1), and three must-verify tests do not verify (issue 2).

Round: 01:55Z to 02:49Z, 2026-12-18 (54 minutes of the 90-minute box; I stopped when the five questions were answered, both test modes were run and the probes stopped finding anything new). Snapshot audited: `build/m4.6/s5/audit-c2` (`refs/tmp/m4.6-s5-c2`, `ce22297f`), binaries `build/frozen-c2/`.
Paths below: `W` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, `A` = `$W/build/m4.6/s5/audit-c2`, `D` = `$W/build/m4.6/s5/auditor-c2` (my scratch: probes `D/p`, logs and Viper `D/out`, batch summaries `D/batch*.txt`).
Marks: [R] = read in code or output I produced this round; [I] = inferred.

## 1. What I reproduced, and what I could not

Reproduced [R]:
- **The VIR self-test:** `cerastes-vir-selftest`: "4582 lowering cases written ..., 1276 rejection cases checked, 0 problems" (`D/st`).
- **Silicon on the 46 `ro_*` self-test files:** 46 PASS, 0 FAIL against their `// expect:` headers (`D/silst.txt`, run with `il-analyst-c4/sil.py`).
- **Programs without a read-only global are unchanged:** 389 existing tests regenerated through the hook with `frozen/c1c` and `frozen-c2`; 309 Viper files, their maps and all 389 logs are byte-identical (`diff -rq D/id/c1c D/id/c2` prints nothing). A sample, not the whole corpus.
- **The C2 tests on the freeze:** all 145 `const_array_*` files in their default mode (c23 for `.c`, c++20 for `.cpp`; logs `D/tout`, checker `D/chk.py`), and the 128 `.c` files marked `c++20` again with `--std=c++20` (`D/toutx`). In each mode the same 13 files miss their `expect:` lines (issue 2); every other file matches. No exit 3 in any run. I did not run the `native-ok` half of the positive tests.
- **The self-test pins the share:** I changed `write / 2` to `write` on the group rows of `ro_local_own.vpr` (`D/mut/`): the expected failure at L122 (the owning callee's permission row) disappears, so the case does detect a full share.
- **C++20 mode of my probes:** 15 false-claim probes re-run with `--std=c++20`: every false claim fails (`D/batchX.txt`).

Not reproduced, or not run:
- **The builders' reports** `edg-backend-c4-report-*.md` and `il-analyst-c4-report-1.md` do not exist. I read the two state files instead.
- **The whole-corpus proof against `frozen/c1b`'s regeneration:** the builder's chain on c2 was aborted (`edg-backend-c4/proof-c2-aborted`). My 389-file sample stands in for it.
- **`refs/tmp/m4.6-s5-c2b`** (frozen 02:01Z, after my snapshot; `lower.cpp` +56/-14, `selftest_cases69.inc` +49): not audited.
- **`check.cpp`:** I read K1, `ro_use_ok`, `ro_walk`, `ro_stmt` and `ro_target` (`check.cpp:8941-9275`); `read_only_rules` itself (K6, K8 to K11's wiring, from `:9276`) I tested by probes only.
- **`doc/`, `internal/encoding.md`, `scripts/lint_mutate.py`:** not read.
- EDG configuration and `il-inventory.md`: C2 changes neither; not re-audited.

## 2. The five questions

**1. No write, `owns` or escape verifies.** [R] Every form is refused or fails:
- Casts: `(int *)p`, `const_cast`, through `uintptr_t`, through `const void *`, `(int **)pp` are refused (`unsupported_expression` or `unsupported_type`; probes w02 to w05, w12, w15, w23 to w25).
- Without a cast the front end rejects it (error 167-D or 513-D: w01, w10, w13, w19 to w22, w27). `K[0] = 2` and `K[1]++` are error 137-D.
- `free((void *)p)` is refused; a union is refused; `owns_range` on a `const` pointee is refused where it is declared.
- A pointer returned by a callee (w07, w09) or stored through `**pp` by a callee (m04): the read at the receiver fails with `permission`, `lifetime`, `out-of-bounds`.
- `return T` of a `static const` local is refused (w08).
- Viper level: nothing in the C2 diff of `lower.cpp` emits `inhale` or `assume`; the only source of permission to K is `program_start`'s rows at `write / 2` (`lower.cpp:2047`, `:13419`).

**2. Shares and aliasing.** [R] Sound, with one inaccurate claim in the design (issue 4).
- Beside a mutable global, an owned range and a pointer local: false claims fail (c06 to c08, e06). `check(0)` after `program_start` fails with K, a mutable array and a literal together (c06).
- `if (p == q)` over a literal's pointer and K's with `L = 1`: `check(0)` in the branch fails (c02), a wrong `strlen` claim fails (c03).
- One-past-the-end comparison between two blocks is a `pointer-comparison` error, for `const` and mutable arrays alike (c04, c05).
- Two and three sites rooted at one K: the tests' wrong twins fail; a range past the end through a pointer local is a mapped `permission` (e12).

**3. Holders and contracts.** [R]
- The new framing disjunct in `contract_read` (`lower.cpp:15020-15044`) applies only when the read's base, peeling `ReportAt`, is syntactically `GlobalAddr` of a read-only global. A read through a pointer parameter takes no new branch. This is narrower than the design's text.
- A function that does not hold K cannot reach it: the branch is an `internal_error`, and naming K in a contract makes the function a holder (`vir.cpp:3948`).
- An unbounded contract read is `out-of-bounds` in `__wf` (c11, c12); the `0` default of the chain cannot be used to verify a wrong caller (c12: both the `__wf` row and the caller's check fail).
- `inv_elem`'s `carried` change (`lower.cpp:6496`): an invariant reading `K[j]` in a loop that touches no memory works, nested too (c09, e02); out of bounds is reported at the invariant (c10).
- Same-named `static const` locals in two functions and in two blocks of one function keep their own values (c13, c14).
- A call of `main` is refused (c20), so `program_start` cannot be inhaled twice.

**4. The values and rule E.** [R] Every false claim failed, every true one verified:
- Strings: escapes, an embedded `\0`, UTF-8 bytes, concatenation, a braced string, the terminator and the zero rest (v10, v11, h01, h02, c23).
- Integers: octal, hex, binary, casts, an enumerator, `sizeof`, `INT_MIN`, 64-bit and `__int128` values, a sparse 100000-element table (i03 to i05, v29, v30, s01, s02).
- Plain `char` holding 200, `short` holding 70000: a `conversion` error at the initializer (stricter than C; fail closed).
- Designators, C23 `constexpr`, wide and UTF strings: refused. C++ dynamic initializers (global and `static` local): refused (v18 to v20).
- Rule E (`encode.cpp:3481`): the cell comes from `Global::elems`, the source of `program_start`'s rows. An out-of-range constant index is the front end's error 175-D in C and C++ (v14, v15, k04, k05). A tentative definition, `extern` then a definition, and a block-scope `extern` read the right cells (v24, v25, f04).
- `__func__`, `__FUNCTION__`, `__PRETTY_FUNCTION__` are refused (n01 to n06).

**5. The refusals.** [R] All of K1 to K13 and (a) to (g) that I tried are user diagnostics at the C line; none was an internal error (batch D, 35 files, plus the tests). `bool`, `_Bool`, enumeration, structure, pointer, matrix, `volatile`, `_Atomic`, `double`, zero-length, `thread_local`, `weak` and `alias` attributes: refused. Two message matters are issues 5 and 6.

## 3. Issues

**1. should fix: the lint has no read-only rows, and rejects every C2 program.**
`A/scripts/lint_viper.py` has no match for `read-only-global`, `read_only` or `RO1` to `RO7`; neither has the worktree's copy at 02:31Z. Run on one C2 program (`D/lint1/v11_str_true.c.vpr`, `CERASTES_JOBS=1`) it reports 8 problems: line 35 "the first row is not `acc(loc(GB_g(), k).v_t)`", and lines 58 to 60 and 69 to 71 "`forall` outside the shapes of decision 0059". Fail closed, but:
- `scripts/check.sh` cannot be green with any C2 test present;
- part-c2-vir.md section 7 rests on RO2 (one group), RO3 (byte for byte) and RO4 (no other row): none exists to check yet. I checked those properties by reading `lower.cpp` and three emitted files, not by tool.

**2. should fix: 13 of 145 C2 tests do not meet their `expect:` lines on the freeze, in both modes.** None is a wrong program verifying.
- Three must-verify tests fail with `overflow` in their own arithmetic: `tests/memory/const_array_range_arg.c` (L12, L14), `const_array_two_sites.c` (L12, L14, L19, L21), `const_array_local_range.c` (L23, L25). They are the only positive tests that use `cerastes_reads_range`, so **K as a read-range argument has no passing must-verify C test** (invariant 2). The VIR cases `ro_range_arg` and `ro_two_sites` do pass.
- Seven must-fail tests report their error plus an `overflow`: `negative/const_array_contract_wrong_ensures.c` (L12), `_pointer_local_read_wrong.c` (L12), `_range_arg_lend_conflict.c` (L20), `_range_arg_offset_past.c`, `_range_arg_past.c`, `_range_arg_wrong.c`, `_two_sites_wrong.c` (L12, L14 each).
- `negative/const_array_reject_bodyless.c` **verifies**: `peek` is never called, so its contract is never read. Older than C2: `frozen/c1c` also verifies a never-called bodyless function whose contract it would refuse (`D/p/r01_bodyless_older.c`). With a call the refusal is given (d34, d35).
- `negative/const_array_reject_predicate.c`: gives `unsupported_expression @ L12`, expects `cerastes-predicate @ L10`.
- `negative/const_array_static_local_recursive_wrong.c`: gives one `postcondition` (L16), expects two (L16, L19).

**3. should fix: three user programs end in exit 3 ("cerastes bug").** All fail closed.
- A callee that takes `reads_range` in `requires` and does not give it back, then a call of a holder: "Silicon's own check of the precondition of `first`" (`D/p/c15_lend_noreturn_share.c:7`).
- The same in a holder other than `main`: "Silicon's own check of the postcondition of `f`" (`D/p/e04_lend_nonmain_noreturn.c:6`). The group rows of `lower.cpp:33069-33076` have no mapped text.
- A pointer local tied to K passed to a callee that holds K (`D/p/c01_lend_local_holder.c:7`): the design's known gap (2.10).
The class is C1's (Audit C1 should-fix 1); these instances are new with C2.

**4. should fix (wording and a pin): "no store into either verifies" is not true as written.**
Record 0075 item 11 (e) and part-c2-vir.md section 7 ("unprovable in every model"). In `D/p/f02_alias_store_change.c`, inside `if (p == q && m == p)` with `p` a literal's pointer, `q` K's and `L = 1`, the store `*m = 120` passes its permission row (`assert !((perm(v_m__0.v_schar) != write) || ...)`, line 120 of `D/out/f02_alias_store_change.c.vpr`): no `permission` error is reported, and the failure is the later value row "Assertion loc(GB_K__0(), 0).v_schar == 97 might not hold" (exit 3). `D/p/g02_alias_vacuous.c` verifies `check(0)` in such a branch.
This is sound only by the record's last clause: a named object is never a literal's array, so the branch runs in no conforming execution. I agree with that for C and C++. The text should say "on a reachable path", and a test should pin the dead-branch behaviour, since the argument now carries the whole case.

**5. should fix: rule E refuses constant indexes that are not a single literal, with no pin.**
`encode.cpp:3518-3523`. In C mode `T[1 + 1]`, `T[N - 1]` (N a macro), `T[(size_t)1]`, `T[sizeof T / sizeof T[0] - 1]` and `T[+1]` are refused ("whose index is not a literal constant"); `T[1]`, `T[(1)]`, `T[1u]`, `T[N]` and an enumerator verify (`D/p/j0*_idx.c`). Fail closed. Record item 11 (d) says "a constant in-range index" without the limit, and no `const_array_*` test holds this refusal. `T[LEN - 1]` is common C.

**6. should fix (message): an address-taken pointer local tied to K reaches the K2 backstop.**
`const int *p = K; const int **pp = &p;` (`D/p/m01_addr_taken_init.c:4`, `m02`): the encoder registers the site (`encode.cpp:34908-34925`, `:37217-37224`) and `check_program` refuses. The user sees K2's text ("the address of a read-only block outside a read, a call argument or a pointer local's value") at the right line. Not an internal error, but the design says the encoder reports first.

Notes:

**7. note: `const A3 U` is accepted, against the gate's text.** `typedef int A3[3]; static const A3 U = {4, 5, 6};` verifies with the right values (`D/p/j20_typedef_only.c`), while `typedef const int T3[3]; static T3 K` is refused. `written_as_array_declarator` (`encode.cpp:1493`) sees an array type because the front end rebuilds it. No soundness effect.

**8. note: the `__wf` tie has no must-fail test.** `lower.cpp:35772`. It is a completeness row (`in K ==> post == pre`), sound because K is never written.

**9. note: two message texts.** `&K` as a pointer global's initial value says "S15" where the record says M8 (`D/p/d13_ptr_global_init.c`). `const int K[2] = {1, K[0]};` in C++ is refused as "a range designator (GNU)" (`D/p/n07_self_init.cpp:3`).

**10. note: a loop invariant that reads through a pointer local tied to K is a mapped `permission` error** ("which this loop does not hold"; k01, k02). Fail closed; `K[j]` by name works.

## 4. Older than C2
- The never-called bodyless contract that is never read (issue 2, fourth item).
- The class of issue 3 (an unmapped Silicon failure at a lend).
- The one-past-the-end comparison rule and the refusal of casts, unions and `free` of a `const` pointee, on which question 1 rests: all unchanged by C2.

## 5. Processes
None of mine is left (checked with `ps` at 02:37Z). The Silicon and z3 processes running then belong to `test-mutator-c4`'s `viper_mutate.py`. I edited no repository file; everything I wrote is under `build/m4.6/s5/auditor-c2/` and the two files `build/m4.6/s5/auditor-c2-state.md` and `auditor-c2-report-1.md`.
