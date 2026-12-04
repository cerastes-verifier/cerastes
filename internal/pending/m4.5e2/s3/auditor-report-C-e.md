# Audit round C-e, snapshot refs/tmp/e2-j44 (174741ea): second re-read, question 543's rule

**Result: no wrong program verified, and no exit 3 comes from this diff. Every probe that exited 3 in C-d for F1 or F2 now exits 2 at the application's line. Two should-fix findings: the rule also rejects a form the base verified (a matrix row for a pointer parameter the callee's clause does not take), and the new message's workaround reaches two older internal errors in its natural use.**

All runs used `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/cerastes` (sha256 `fe586264…`, same at start and end). `diff -rq` of that worktree's `src` against the audit worktree's `src` is empty, and nothing in `src` is newer than the binary. Probe files are under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-e/` (called `A/` below). `A/ledger.txt` maps findings to files; `A/results.txt` has one line per run (697 runs: 615 on e2-j44, 82 on the main checkout's pre-session binary). Nothing was edited, built, committed or checked out; `ps` shows no process of mine.

## 0. First: wrong verdicts and exit 3

- **Wrong program verified:** none found.
- **Exit 3 from this diff:** none. The new guard's text ("instantiated at an application") appears in no output.
- **All 33 exit-3 runs on e2-j44, classified:**
  - **9 Silicon timeouts at 300 s.** `b3_apply_inv`, `b3s_n_ok`, `b3s_n_w0_ok`, `b3z_n_ok` timed out in C-c too, and their kept Viper is byte-identical to C-c's. `n/n03` (c23) timed out under load 12 to 18; with `--timeout=850` it gives the right verdict in 215 s (`n/n03t`).
  - **8 are N1.** `b5c`, `x07n`, `x07x`, and my `w/w5`, which is byte-identical on the base binary.
  - **16 are the addendum's older error** (section 2).

## 1. Findings

### S1. Should-fix: the rule rejects a program the base verified, so item 3 and item 4's last question do not hold for that form

```c
// A/d/d03_unnamed_row_chk.c: base "verified" in both modes; e2-j44 exit 2, new text at L5
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int f(void) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mu(a, m[1], 3) == -1); return a[0] + m[0][0]; }
```

- **Forms hit:** `m[1]`, `m[0]`, `c[1][0]` of a three-dimensional local, `gm[1]` of a global matrix in `main`, in a `check` and a loop invariant (`d03`, `d05`, `d09`, `d12`, `d13`). The list is not exhaustive; I did not probe a row of a member matrix.
- **The base handled it correctly:** it verifies these and fails the wrong twin (`d10`, exit 1).
- **Cause:** the rule tests any pointer-typed `ElemAddr` among all arguments (check.cpp:6483 to 6489). A row is such a node, and `u` is a parameter that neither an atom nor the quantified clause names, so the lowering never puts it into the clause.
- **Not hit:**
  - The same argument to a callee without a quantified clause is unchanged (`d11`, byte-identical on both binaries).
  - `&a[1]`, `&p[1]`, `&q[1]` for that parameter were already rejected by the base's encoder (`d01`, `d02`, `d07`), and a row of a row parameter in a contract too (`d08`).
- **Attribution to this diff is read, not run.** There is no j43 binary; the removed walk only looked at arguments of the clause.
- **Record 0065 item 10 is wrong for this form in two sentences:** "Part C therefore changes nothing: an argument at an offset is rejected, as before this milestone" and "a bare argument takes the paths it took". `m[0]` is a bare argument in any reader's sense.
- **The message is wrong for it:** it says the application "passes a pointer at an offset (`p + c`, `&p[c]`)".
- **No test pins it.** No test in the tree has the form (item 4).
- **Fix, either way:**
  - Narrow the test to the arguments the callee's atoms or quantified clauses name (the `named` set). The guard at lower.cpp:29698 must be narrowed in the same change; narrowing the checker alone turns `d03` into an exit 3.
  - Or keep the rule, pin the form with a rejection test, and correct the record and the message.

### S2. Should-fix (text): the workaround the new message recommends ends in an older internal error in two natural uses

- **In a contract** (`A/p/q10`, `q11`, `q12`): `q == p + 1 && mn(q, n - 1)` with the fact stated over `p` (`cerastes_forall(nonneg, p, n)`) and no quantifier written over `q`.
  - The function alone verifies (`q10`).
  - A caller that passes `a + 1` exits 3 with the addendum's error (`q11`).
  - A caller that passes a pointer variable has no internal error (`q12`).
  - With a quantifier over `q` written in the same contract, callers get right verdicts (`w/w1`, C-c's `b6a`).
- **In a `check`** (`A/w/w5`): a pointer variable set to `a + 1` and a callee whose clause has an unindexed read (`minfirst`) is N1, exit 3, byte-identical on the base binary. In a loop invariant the same is right (`w/w6`).
- Both mechanisms are older than this session and fail closed. The message could name the two conditions, or the record could list both with N1.

### Notes

- **N-a.** lower.cpp:11831 to 11832 still names `clause_unindexed_read`, which this diff removes.
- **N-b.** No self-test case pins the new guard (no `ru` case; the kit has one for another backstop, `e2c3b1_row_at_offset_backstop`). Its firing rests on the il-analyst's mutation M1, which I did not reproduce.
- **N-c.** The briefing's "unchanged" lists are wrong for some files. `x08*`, `x10a`, `x13*` and `x07o` to `x07v` except `x07r` apply a quantified callee at an offset; they are item 1 files and are rejected as the rule requires.
- **N-d.** `p + 0` and `&a[0]` are refused too (`h13f`). `&*(p + 1)` draws the new text in C23 and the older "address of a cell" text in C++ (`h13c`, the recorded mode difference).
- **N-e.** A parameter the clause does not name is refused when its argument is a top-level `p + 1` (`h24a`, `h24c`). `c ? a + 1 : a` there is refused by the encoder, so no offset shape escapes.
- **N-f.** Session test files changed under me (deleted or edited between 05:38 and 05:47). They are outside the diff and I did not audit them. The new pin `tests/memory/negative/ptr_spec_reject_apply_quantified_callee.c` reports 9 lines per mode with no header mismatch.

## 2. The orchestrator's addendum: the dating is confirmed

- **Same on both binaries, byte for byte, both modes:** `c_array`, `c_derived`, and my `q01`, `q02`, `q06`, `q14` exit 3 with "the pointer a quantified read subscripts is not a variable (a call binds it to a local)".
- **`c_second` and `q11`:** exit 3 now; the base rejects them (exit 2) only because `q == p + 1` in a contract did not exist. The no-offset analog `q14` (`q == p`, caller `f(a, a, 4)`) exits 3 on the base.
- **No variant found** where the exit 3 needs an offset or a session form and the same program without it is fine at the base.
- **A pointer used as a value is not needed.**
  - `q01` is `minfirst(q, 1)` with `n == 1`; `q02` is `mn(q, 1)` with `q[0] >= 0`. Neither uses a pointer as a value, and both exit 3 on both binaries.
  - What they share with `c_array` is that the application's precondition holds without a quantifier written over `q`.
- **Mechanism, as read:**
  - At a call, `fq_base_formals` (lower.cpp:11656, used at 16229 to 16262; main: 11288, 15754) binds to locals only the parameters that a quantifier written in the called function's `requires` subscripts.
  - A clause of a `pure` callee instantiated by an application in that `requires` is not seen, so its base stays the raw argument.
  - The trigger term needs a variable (lower.cpp:12007).
- **Conditions:** a call from code; the called function's `requires` applies a quantified-clause callee to a parameter; no quantifier written in that `requires` subscripts the parameter; the argument is not a variable (`a`, `&a[1]`, `a + 1`).
- **Controls with no internal error, same on both binaries:**
  - a written quantifier (`q03`), a pointer variable (`q04`, `q07`), a parameter (`q05`);
  - the application in the `ensures` only (`q15`, verified).
  - `q03`, `q04`, `q07` and `q12` end in my caller's own `overflow`, so they show "no internal error", not "verifies".
- **The orchestrator's function-alone probes:** `w_bare`, `w_eq`, `w_eq_mixed` verify on both; `w_offset` verifies now and is rejected at the base.

## 3. Verdict per item

### Item 1: holds

**Reruns: 123 x-probes and 29 b-probes, both modes, 304 runs.** I classified each file from its source (`A/classify.py`): class Q applies a `pure` function whose contract holds `cerastes_forall` to an argument that holds `+` or `&`.

| Before → now (both modes unless said) | Files |
|---|---|
| 3 → 2 (C-d's F1 and F2) | `x07a`, `x07b`, `x07d`, `x07e`, `x07i`, `x07j`, `x07w`, `x07y`, `x15a` to `x15d` `_contract` and `_inv`, `x15f`, `x15h` |
| 0 → 2 | `x02a`, `x02c`, `x07f`, `x07o`, `x07t`, `x08a`, `x08g` |
| 1 → 2 | `b5f`, `x02d` to `x02f`, `x07g`, `x07m`, `x07p`, `x07q`, `x07s`, `x07u`, `x07v`, `x08b` to `x08f`, `x08h`, `x10a`, `x13a`, `x13b`; against C-c: `b4`, `b6b`, `b6c` |
| 2 → 2 | `b5a`, `b5b`, `b5d` (3 in C-c), `x01b` to `x01d`, `x01f` to `x01h`, `x03a` to `x03c`, `x04a` to `x04i`, `x05a` to `x05g`, `x05i` to `x05w`, `x06a` to `x06f`, `x07c`, `x07h`, `x07k`, `x11a`, `x11b`, `x12a` to `x12d`, `x14a` to `x14c`, `x15e`, `x15g` |
| 0 → 0 | `b5e`, `x01a`, `x01i`, `x02b`, `x07l`, `x07r`, `x09a`, `x09d`, `x15a_bare` to `x15d_bare`; against C-c: `b3o_n_ok1`, `b3o_n_ok2`, `b3s_n_uninit_ok`, `b3s_p_ok`, `b3s_p_write0_ok` |
| 1 → 1 | `x01e`, `x09b`, `x09c`, `x09e`, `x15i`; against C-c: `b1`, `b2`, `b3s_n_entry`, `b3s_n_past`, `b3s_n_uninit`, `b3s_n_w1`, `b3s_n_w3`, `b3s_p_below`, `b3s_p_past`, `b3s_p_write`, `b6a` |
| 3 → 3 | N1: `b5c`, `x07n`, `x07x`; timeouts: `b3_apply_inv`, `b3s_n_ok`, `b3s_n_w0_ok`, `b3z_n_ok` |
| c23 0 → 0, c++20 2 → 2 | `x05h` |

The full per-run table is `A/table-xb.txt`.

- **Class Q: 200 runs, all exit 2.**
  - 170 print the new text.
  - 30 are refused by an older rule first: at the callee's definition (`x04c`, `x04e`, `x04f`, `x04h`, `x05w`, `x06b`, `x06d`, `x12a`, `x12b`, `x12d`, `x14a` to `x14c`), by the encoder (`x05g`), or by C++'s `&*` rule (`x05e`, `x06e`).
- **All 36 runs that exited 3 in C-d for F1 or F2 exit 2 now.**
- **One error per application, at its line.** Across all my probes, 266 runs print the new text; in 252 the errors' lines equal the applications' lines with no other error (`A/count.py`). The other 14 are `h14` (a multi-line application my scanner cannot see; the error is at its first line, L6) and S1's row probes.

**The hunt (`A/h/`, table in `A/table-new.txt`): nothing escapes.**
- **Refused by the encoder** ("pointer arithmetic … below the argument's own top node"): a conditional (also for a parameter the clause does not name), a cast, `(p + 1) + 1`.
- **Refused by older rules:** a comma, a cast through `void *`, `&(&p[1])[1]`, `p + 2 - 1`, `p - 1`, `&p[-1]`, `p + c`, `p + (2 - 1)`, member and row forms for the named pointer.
- **New text at the application:**
  - spellings: parentheses, `1 + p`, `p + 0`, `&a[0]`;
  - arguments: two pointers in every combination, a static local array, a global array in `main`;
  - positions: an argument of another application, a `?:` arm, `||`, `!`, an `ensures`, a loop invariant, a do-once invariant;
  - the callee's clause: in its `ensures`, under `||`, in a `?:` arm, in a second `requires`.
- **Refused elsewhere:** as a quantifier's trailing argument, in a measure, in a `pure` body or `requires`; the lambda form `cerastes::forall` in the callee is refused at its definition.
- **Not inlined:** pointer variables (`const int *const q`, a `constexpr` pointer, a stepped pointer) stay variables and get right verdicts (`h05a`, `h05b`, `h05d`, `h05e`).
- **An integer argument that holds an offset pointer** gets right verdicts (`h09a`, `h09b`).
- **A callee of the callee:** a callee without a quantified clause that applies one in its body, at an offset, gets right verdicts with F1- and F2-shaped clauses (`n03` to `n06`).
- **A call at an offset** of a function whose contract applies a quantified callee to bare formals gets right verdicts (`n01`, `n02`).

### Item 2: holds

- **Outcomes:** `b1`, `b2`, the `b3s` set, `x01a`, `x01e`, `x09a` to `x09e` have their earlier outcomes. `b1`, `b2` and the `b3s` set match C-c's output byte for byte; the x-probes match C-d's after the directory name.
- **Kept Viper:** of the 104 class-N runs, 72 have byte-identical Viper to the earlier round (35 against C-d, 37 against C-c, the four timeout files included), 29 have none now or before (rejections and N1), and 3 had no earlier run in that mode.

### Item 3: holds, except S1's form

- **N1:** `x07n` and `x07x` are byte-identical to C-d's outputs after the directory name. `b5c` is identical to C-c's j42 output; no j43 output of `b5c` exists.
- **Bare forms:** `b5e`, `x15a_bare` to `x15d_bare`, `x15i`, `x07l`, `x07r` have their C-d outcomes.
- **Workarounds verify and their wrong twins fail:**
  - contract with callers: `w1` fails only at L7, L8, L9, L10; `b6a` as in C-c;
  - check: `w2` fails only at L7, L8, L9; `w4` only at L6, L7;
  - invariant: `w3`, `w6`.
- **Exceptions:** S1 (a row is rejected) and S2 (two uses reach older internal errors).

### Item 4: the diff holds nothing else; the last question is "yes, fail closed"

- **Read:** every hunk of check.cpp, lower.cpp and `selftest_cases43.inc`.
  - The walk is removed.
  - `read_not_indexed_by_bound` stays for `forall_shape` (check.cpp:2999).
  - The guard is 12 lines.
  - The two texts are reworded; C probes print "the index of an element permission atom" for `owns(p[..])`, `owns(*(p + ..))`, `reads(*(p + ..))` and the C++ attribute spelling, and "the offset of a range permission atom" for ranges (`A/v/`).
  - The needle "cannot be applied to a pointer at an offset" occurs once in `src`.
- **`apply_site_forall` is the only place** the lowering instantiates a callee's `Forall` over an application's arguments. Its callers are `apply_node` (29758), `apply_inv` (29928) and `apply_check` (30138). `apply_conjuncts` and `wf_application_facts` skip the quantified lines; the Viper function's own `requires` carries them over the formals.
- **Can an existing program meet the refusal?** No test does; a program can (S1).
- **Reproduced (`A/repro.done`):**
  - self-test: "4077 lowering cases written, 717 rejection cases checked, 0 problems"; the base's 7,476 files identical, 678 new; against C-d's j43 files 10 missing (the five removed cases with their maps), 0 differ, 0 new;
  - regeneration: 8,048 of 8,048 written; of 8,042 entries in common with C-d's, 8,034 are identical; the 16 differences are in 8 session test files absent from main;
  - rejection record: 2,792 runs, 4,445 lines, no changed or removed line; 6 added runs in 4 new session files.

## 4. Not read, not run, deviations

- **Not reproduced:** the il-analyst's mutations M1 and M2, its Silicon run of six cases, and its `tests/` hit list.
- **Not run:** `check.sh`, `run_tests.py`, the lint, any mutant.
- **Not tested:**
  - "under `old`": `h10f` hit a front-end error first;
  - a global array plus a constant in a contract reaching the new rule: the encoder refuses it first (`i11a`);
  - the stacking of the root rule with the new rule: not reached from C.
- **Not read:** the session's test files, `doc/`, the encoder beyond its messages.
- **Deviations:**
  - I ran the main checkout's binary on 41 probe files for dating (`A/base-out/`).
  - I wrote main's `check.cpp` and `lower.cpp` to the session scratchpad to read them, outside `audit-C-e`.
- `A/` holds 382 MB; `A/regen` (275 MB) and `A/vir` (90 MB) are reproducible and can be deleted.
- Longest runs: 300 s (timeouts), 215 s (`n03t`).
