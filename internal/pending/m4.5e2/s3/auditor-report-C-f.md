# Audit round C-f, snapshot refs/tmp/e2-j45 (46ee349a): last re-read of `quantified_callee_offset`

**Result: no wrong program verified and no new exit 3, but one more form the base verified is still rejected (F1, should-fix, fail closed).** An array's decay or an element's address under a written cast, passed for the unnamed parameter of a callee with a quantified clause, verified at the base and is rejected now. Rows are right: every row form the base accepted is accepted with byte-identical Viper. Items 1(a), 2, 3 and 4 hold; item 1(b) holds in one direction only.

Everything below is under `A/` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-f/`. `A/ledger.txt` maps findings to files.

## 0. First: wrong verdicts, base-verified programs now rejected, exit 3

- **Wrong program verified:** none found.
- **Program the base verified that is now rejected:** yes, F1 below. It is not introduced by this diff: j44's test was any pointer-typed element address (read; there is no j44 binary). It does falsify the diff's claim "exactly what the base did not accept".
- **Exit 3 that is not an older one:** none. The guard's text ("instantiated at an application") is in no output.
- **All exit 3 runs, classified:**
  - **N1 (8 runs):** `b5c`, `x07n`, `x07x`, `w5`, both modes, full runs, whole output identical to C-e's after the directory name.
  - **Older call-binding error (16 runs):** `c_array`, `c_derived`, `c_second`, `q01`, `q02`, `q06`, `q11`, `q14`, whole output identical to C-e's.
  - **Silicon timeouts:**
    - `d10` at 300 s, both modes, under the timed test run's load (34 to 38). Rerun as `d/d10t` with `--timeout=850`: exit 1 at the check, both modes.
    - Base `a04` c23 at 300 s under the same load. Rerun: exit 1 at L6.
    - `e28`'s wrong twin: 300 s on j45 in both modes and on the base in c23; 850 s on j45 (`e28t`). **Not determined.** Its `ok` half verifies on both binaries and the Viper is byte-identical to the base's.

## 1. Findings

### F1. Should-fix (fail closed): an element address under a written cast for the unnamed parameter is rejected, and the base verified it

```c
// A/e2/f01_array_cast.c: base verifies `ok` and fails `bad` at L6 only, both modes; e2-j45 exit 2, new text at L5 and L6
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(void) { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(mu(a, (const int *)b, 3) == -1); return a[0] + b[0]; }
```

- **Forms hit (17 files, 33 file/mode pairs):**
  - `(const int *)b`, `(int *)b`, `(const int *)(b)`, a double cast, `static_cast<const int *>(b)`;
  - `(const int *)s.a`, `(const int *)v[1].a`, a static local array, a global array in `main` and in a function;
  - `(int **)pa` for an `int **u`;
  - `(const int *)&b[1]`;
  - `(const int *)a`, the array the clause reads, passed for `u`;
  - a callee whose clause is only in its `ensures` (`g13`);
  - positions: a `check`, a loop invariant (`f20`), a do-once invariant (`g17`).
- **Base evidence:**
  - Full runs with the wrong twin (`f01`, `f02`, `f20`, `g01`, `g08`): `ok` verifies and the twin fails at its line only, both modes.
  - `ok` alone (`A/e3ok/`): exit 0 for `g01`, `g03` to `g08`, `g10`, `g11`, `g13`, `g17`. `g02` has only my probe's own overflow in its `return`.
  - `h14` and `h15` were classified only (the base writes Viper), not run to a verdict.
- **Now:** exit 2 with the new text at the application's line, both modes.
- **Not in a contract.** `(const int *)&q[1]` and `(int *)ga` in a `requires` or `ensures` are rejected by both binaries (`A/e4/h01`, `h02`, `h06`, `h12`).
- **Cause, as read:**
  - A cast between pointer types with the same pointee returns the operand's node (encode.cpp:17562 to 17600), so the cast leaves no trace in the VIR. `(const int *)b` is `ElemAddr(AddrOf b, 0)`, and `(const int *)&b[1]` is the node `&b[1]` builds.
  - vir.cpp:2396 refuses every element address that is not `matrix_row_decay` for an unnamed parameter.
  - The base's refusal was syntactic, on the argument's top node in its encoder (aeffe16c encode.cpp:8428 to 8438: `p + c`, `p - c`, `&p[c]`). A cast on top escaped it.
- **Texts that are wrong for it:**
  - Record 0065 item 10 (ii) says "one of Part C's forms … the base's encoder rejected those"; the code says "not a row decay". They differ exactly on F1.
  - The same sentence is in vir.h:1234 to 1239, check.cpp:6475 to 6480 and lower.cpp:29695 to 29699.
  - The message says "passes a pointer at an offset" and advises `q == p + 1`; `(const int *)b` has no offset.
- **Context for the decision:**
  - At the base the bare `b` is refused for the same parameter ("an expression of type int[3]*"), on both binaries. The cast was the only spelling that passed an array there.
  - A pointer variable works: `const int *q = b; mu(a, q, 3)` verifies and its twin fails at its line (`A/e4/k10`, both modes).
  - No file under `tests/` or the doc examples that holds a `cerastes_forall` has a pointer cast (grep).
  - Report 19 section 5b tested bare decays only, so its "no second finding" does not cover casts.
  - This is the second finding of this kind on question 543's rule after S1. That bears on the plan's section 13; I do not decide it.
- **Fix directions (read, not built):**
  - **Encoder rule.** Put (ii) where the cast is visible: refuse `p ± c` and `&p[c]` at the argument's top node, as the base did, and reduce the shared predicate to (i). This is exactly the base, but it is encoder code after the last audit.
  - **Drop (ii).** Accept every element address for an unnamed parameter. This newly accepts `mu(a, b + 1, 3)`, so the record's "Part C changes nothing" goes, and it needs tests and twins.
  - **Keep the code.** Correct the record's (ii), the three comments and the message, pin the form with a rejection test, and list it for M8.
  - "Exactly the base" cannot be written in the shared VIR predicate alone, because `(const int *)&b[1]` and `&b[1]` are one node.

### Notes

- **N-a.** The rule tests the argument's top node only. `k ? &b[1] : &b[0]` for the unnamed parameter is accepted by both binaries with identical Viper (`A/e4/h07`, classified only). So (ii) refuses an element address under a cast but not inside a conditional.
- **N-b.** `if (app.callee != nullptr)` at lower.cpp:29700 guards a null that cannot arrive: `apply_node` dereferences `e.callee` first.
- **N-c.** `rq(a, b, 3)`, bare arrays for a callee whose `requires` clause takes a second pointer as a value, reports `out-of-bounds` on both binaries with identical Viper (`A/e/a10`). Not investigated; not this diff.
- **N-d.** The session worktree changed during the round, outside the snapshot. At 08:12 `src/viper/selftest_cases43.inc` lost the two cases `e2c4b_unnamed_row_invariant_ok` and `_wrong_fail`, and `build/cerastes-vir-selftest` was rebuilt at 08:13. `build/cerastes` did not change, and `src/vir` and `src/backend` are still identical to the audit worktree's.

## 2. Verdict per item

### Item 1(a), `named`: holds

- **The set is the base's (read).** The statements are those of aeffe16c `apply()`: the formal base of a `requires` atom, plus a pointer formal among a `requires` quantifier's trailing arguments. The one added conjunct, `k < g.params.size()`, follows from the arity check.
- **The set is complete for atoms.** `pure_contract_rules` (check.cpp:6548 to 6571) refuses any `requires` atom of a `pure` function whose base is not a formal.
- **Any element address for a named parameter was rejected at the base.** `array_of_named` accepts only `AddrOf` and `GlobalAddr`.
- **A callee whose clause is only in its `ensures` (`A/e/a01` to `a15`):**

| Callee | `g(a + 1, n)` or `g(…, b + 1, …)` | `g(m[1], n)` or `g(…, m[1], …)` |
|---|---|---|
| `en`: `a` named by the atom | rejected by both | rejected by both |
| `eu`: `u` named by nothing | rejected by both | accepted by both, identical Viper; verifies; twin fails at its line |
| `ec`: `u` a trailing argument of the `ensures` quantifier only | rejected by both | accepted by both, identical Viper; verifies; twin fails at its line |
| `rq`: `u` a trailing argument of a `requires` quantifier | not probed | rejected by both |

- **Each is right.** The lowering never instantiates an `ensures` clause at an application: `pf_lines` takes its `Quant` lines from `requires_` only (lower.cpp:29349 to 29397), and `wf_application_facts` skips an `ensures` that holds a quantifier (30539). The clause is the Viper function's postcondition. Rejecting the offset is a superset and equals the base.

### Item 1(b), `matrix_row_decay`: holds one way, not the other

- **Nothing but a base-accepted row passes: holds.** Classification pass over 184 probe files, both binaries, both modes (`A/tableA.txt`):

| Base → now | File/mode pairs | What |
|---|---|---|
| accepted → accepted | 117 | Viper byte-identical in all 117 |
| rejected → rejected | 215 | same error lines, except `z11` (both reject at L4; the base adds its old offset errors at L6 and L7) |
| accepted → rejected | 33 | F1's 17 files |
| rejected → accepted | 2 | `k02`: a callee without a quantified clause at `b + 1` (Part C) |

- **Row forms accepted by both:**
  - `m[1]`, `m[0]`, `m[k]`, `(m[1])`, `(const int *)m[1]`, `(int *)m[1]`, `m[k - k]`;
  - three dimensions: `c[1][0]`, `c[1][k]`, `c[k][1]`;
  - roots: a static local matrix, a global matrix in `main`, `s.m[1]`, `ps->m[1]`, `w.t.m[1]`, a global structure's `gs.m[1]`, `v[1].m[0]`, `v[k].m[1]`, a row parameter's `r[1]` and `r[k]` in code, `pm[1]` of a pointer matrix for `int **u`;
  - two rows for two unnamed parameters;
  - `&*m[1]` in C23 only (C++ rejects it on both);
  - positions: a `check`, a loop invariant, a do-once invariant.
- **Out-of-range rows** (`m[2]`, `m[-1]`, `m[k]` with `k <= 2`) are accepted and reported `out-of-bounds` at the application's line on both.
- **Rejected by both:**
  - a row at an offset or the same node by another spelling: `&m[1][0]`, `&m[0][0]`, `&m[k][0]`, `&c[1][0][0]`, `m[1] + 0`, `m[1] + 1`, `&m[1][1]`;
  - `*m`, `*(m + 1)`, `*c[1]`, `*&m[1]`, `*r`, a comma;
  - a row of a local pointer to rows, a three-dimensional global or member;
  - non-rows: `s.a`, `v[1].a`, a bare `b`, `(b)`, `&*b`, a compound literal, `pa`, `&pa[1]`;
  - every row in a contract (`c01` to `c07`).
- **`c[1]` for a row-pointer parameter does not arise.** A `pure` function with a row-pointer or structure-pointer parameter is rejected at its definition on both binaries.
- **Verdicts, not only classes:**
  - The `ok` function alone, 43 files, both binaries, both modes: 42 agree (`A/table-ok.txt`); the 43rd is `k02`.
  - Wrong twins on j45 fail at their line only, both modes: `e01`, `e02`, `e12`, `e13`, `e15`, `e22`, `e33`, `p02`, `i01`, `o01`, `a04`, `a07`, `a11`, `a12`. `e20`, `e24` and `i05` do too, beside my probe's own overflow.
- **Every base-accepted form is passed: does not hold** (F1).

### Item 2, the criterion again: holds

- **Class Q:** 200 runs (100 files of x and b), all exit 2, whole output identical to C-e's. 170 print the new text and 30 are refused by an older rule first, as in C-e. Table: `A/table-item2.txt`.
- **h-probes:** 209 runs, whole output identical to C-e's (196 exit 2, 13 exit 1).
- **One error per application at its line:** in 244 runs with the new text, the error lines equal the application lines with no other error, except `h14` (a multi-line application my scanner cannot see).
- **d-probes:** `d03`, `d05`, `d09`, `d12`, `d13` verify in both modes. `d10` fails at the check (`d10t`). `d11` has byte-identical Viper to the base's and C-e's output. `d01`, `d02`, `d07`, `d08` are rejected by both; `d04` and `d06` are as in C-e.
- **N1:** `b5c`, `x07n`, `x07x` are byte for byte C-e's, as full runs.
- **Workarounds:** `w1` to `w6` and `w3_inv_wrong` were rerun in full, with whole output identical to C-e's.
- **Fast pass only:** b, n and p (including `b6a`, `q10`, `q12`) ran with `--timeout=2`: 78 accepted runs have Viper byte-identical to C-e's and 32 rejected or internal-error runs have identical whole output (`A/table-V.txt`). Only `b5c` was also run in full.
- **Kept Viper of the x, h, d, w reruns:** 60 identical to C-e's, 0 differ, 12 new (the d rows, each identical to the base's).

### Item 3, guard and checker cannot drift: holds

- **One path in.** `lower()` on `Apply` (14328) calls `apply_node`, which calls itself, `apply_inv` or `apply_check`; those three are the only callers of `apply_site_forall`. `subst_formals` and the `Quant` line's node are used nowhere else.
- **No other place reads arguments into a clause.** `apply_conjuncts` and `wf_application_facts` skip `Quant` lines; `pure_function` writes the lines over the function's own formals.
- **The route through a callee's `requires` that applies another callee is closed at the definition,** on both binaries: a value clause that reads memory is refused (`A/z/z01` to `z10`), and a memory-free callee cannot have a valid quantified clause (`A/e3/z11` to `z13`).
- **With the guard removed, an unnamed row does nothing new.** `apply_site_forall` substitutes only the formals in the clause's trailing arguments, and an unnamed parameter is by definition not among them.
- **In the emitted Viper:** of 1,886 quantifiers with a `q<n>` binder in 93 kept files, none holds the unnamed argument (`A/clausecheck.py`). The 20 hits are the `ec` function's own postcondition over its formal, and a loop's framing disjunct naming the structure's scalar member.

### Item 4, the diff holds nothing else: holds

- `collect_quantified_formals` is identical after whitespace and `static` (42 lines); `find_quantifier` is identical (27 lines).
- check.cpp's call site now resolves to the free function; the refusal's text is unchanged.
- The comment at lower.cpp:11831 is re-worded; the guard calls the predicate.
- Outside `src/vir`: 162 lines of self-test cases and 18 lines of record 0065.

## 3. Report 19: reproduced and not

- **Reproduced:**
  - the base evidence for rows and for `p + c`, `&p[c]`;
  - the d and class Q outcomes;
  - the self-test at 07:58 with the binary of 07:07: "4081 lowering cases written, 726 rejection cases checked, 0 problems";
  - the base's 7,476 files identical and 686 new;
  - against C-e's output, 8 files only now and none differ.
- **Not reproduced:** the build and format check, its Silicon run of four cases, and every mutation (G0, C2, R0, R1, R2, N0).

## 4. Not read, not run, deviations

- **Not run:** `check.sh`, `run_tests.py`, the lint, any mutant.
- **Not read:** the session's test files, `doc/`, the encoder beyond the argument, decay and cast paths.
- **Runs:** 770 full (638 on j45, 132 on the base), 746 in the classification pass, 110 in the fast pass.
- **Binary:** sha256 `fd35b586…` at start and end; the base's is `2b7a4518…`. Both trees' `silicon.jar` and `z3` have one sha256 each.
- **Deviations:**
  - I wrote three base sources and one temporary file to the session scratchpad, since deleted; later extracts are in `A/read/`.
  - Five verifier processes ran in parallel for a minute or two, three times.
  - I stopped two of my own batches; their partial outputs were overwritten by complete runs.
  - The first batches ran under the timed test run's load.
- `ps` shows no process of mine. `A/` holds 154 MB; `A/vir` (90 MB) can be deleted, but the self-test binary has since been rebuilt from a changed case file.
