# il-analyst report 1: spike S53 (question 454: form 1 "per type" against form 2 "uniform" for `free`'s rows)

Worktree m4.5e2-s3, 2026-12-05 02:14 to about 03:00 UTC (cap 2 h not reached). Everything I wrote is under `build/m4.5e2/s5/s53/`; I changed nothing in src/, tests/, scripts/ or doc/. No git command, no commit. All Silicon runs held `build/m4.5e2/s5/run.lock`. No process of mine is left running.

## 0. The answer in five lines

- **The decision rule gives form 1.** Form 2 is not 15 % cheaper in any of its three variants: it costs MORE CPU than form 1 over the 22-file sample (+11 % to +20 % of the raw totals, +16 % to +28 % with Silicon's start-up floor of 2.72 CPU-s per run taken off), and 4 to 10 files are more than 1.25x slower (the second half of the rule fails as well).
- **Form 2 as record 0065 item 19 words it (full-permission range place, marked entry rows) changes the verdict of 3 of the 22 existing programs** (false alarms, `insufficient.permission` at the new entry row). With fraction-carrying places 1 program still fails (`heap_loop_param_cursor`).
- Row (a), (b), (d), (e) all behave as the S53 table expects (every program verified or failed at exactly the intended row; every vacuity probe reported). Rows (c) and (f): not run, as ordered.
- T1 and T2 shown by evidence (T2 by a file that WRONGLY verifies: an unsound variant, listed below, not a test to keep as "verified").
- Questions for the orchestrator: section 8. None blocks anything; fail closed against unsound is said for each.

## 1. How the measurement was made

- Command line: `scripts/viper_mutate.py`'s `run_silicon`: `$CERASTES_JAVA -XX:TieredStopAtLevel=1 -XX:+UseSerialGC -Xss128m -jar $SILICON_JAR --z3Exe $Z3_EXE --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 <file>` (one prover). Not `run_tests.py`'s command (16 provers, no JVM options): one prover makes the CPU number mostly the work, not the 16 Z3 start-ups. CPU = `ru_utime + ru_stime` from `os.wait4` of the JVM (its waited-for children, the Z3 process, included). Script: `build/m4.5e2/s5/s53/time_silicon.py`.
- 22 files x 4 forms x 3 repetitions = 264 runs in ONE lock stretch (02:41:13 to 02:52:09 UTC), **4 jobs in parallel** (not 8: a first 8-job pass gave per-file CPU about 1.6x higher for the same file, so I cut to 4), min of 3 per file per form, run order shuffled (fixed seed). Machine: 16 threads; `uptime` at the start of the stretch: load 0.94; at its end 2.92 (my own 4 jobs); nothing else held the lock. Repetition spread is small (max/min <= 1.19 for every file, most < 1.10; no file's verdict differed between its repetitions). Raw: `final.json`, `final.txt`; table by `analyse.py`.
- Floor: an empty method (`floor.vpr`) costs **2.72 CPU-s** (3 runs: 2.72, 2.73, 2.73) at 4 jobs. Every number below includes it unless marked "net".
- The 02:25 rule was in my briefing before I ran anything; I changed no parameter of it after seeing a number.

## 2. The sample and the rewriting

**Source:** the emitted Viper at the session's start, `build/m4.5e2/s4/final/regen/<test>.c.c23.vpr` (copied byte for byte to `s53/f1/`). I scanned the 306 must-verify tests whose c23 Viper has a `free` call or a heap loop place (`cand.txt`): about 270 of them are structure pointees, owner/owning-member programs or `owns_block` contracts (item 17's uncounted `owns_block` keeps meaning one object; a structure block has no range form in H1: arrays of structures are M8). I took every one whose block is a SCALAR `int` and whose `free` rows my rewriting handles with nothing left over: **22 files** (`sample.txt`):

`tests/memory/`: heap_malloc_free, heap_malloc_implicit, heap_leak_paths, heap_calloc_int, heap_call_results_many (36 frees), heap_must_init_block, heap_ref_to_uninit_param, heap_pick_held_member, heap_pick_live, heap_seq_distinct, heap_loop_local, heap_loop_two_blocks, heap_loop_carry_and_free, heap_loop_cell_and_block, heap_loop_alias_assigned, heap_loop_alias_cell, heap_loop_param_atoms, heap_loop_param_cursor, heap_loop_param_reset, heap_loop_param_two_blocks; `tests/vlibc/malloc_explicit.c`; `doc/.../tutorial/heap_cell.c`.

**Named in the briefing but not in the sample, and why** (the rewriter reports a LEFTOVER): heap_struct, heap_free_kinds (struct pointee: `free` of `struct S *`), heap_loop_call_borrow, heap_loop_param_block, heap_loop_member_alias, heap_loop_member_param, heap_loop_reassigned_free, heap_block_then_load, heap_borrow_then_free, heap_consume, heap_owning_result, heap_owns_block_value, heap_ref_to_uninit_result, heap_strict_init_free (struct pointee or an `owns_block` contract on a struct; verified by `cerastes:struct-types` in their Viper and the `owns_block` in their C); heap_loop_nested_return (nested loops: my rewriter's one label per loop does not handle `kv_h1__1`). So the sample is scalar-`int` only: form 2 on a structure pointee is not what H1 builds (its place would be 0064 item 7's leaf paths), so it is **not measured**.

**Rewriting** (`mk_uniform.py`, header explains each rule; the text is the lowering's own: `block_rows` L9078-9200, `block_lens` L8797, `range_perm` L5737, `range_quant` L5825, `emit_marked_row` about L5780, the array local's place text of `array_loop_fill.c.c23.vpr`). What changes, per file:

- **A. the deallocation view** (`method f_free__N`, its `requires` block part): `(len(block_of(P)) == 1)` becomes `true`; `acc(P.v_int)` and `acc(P.d_int)` become `forall k: Int :: { loc(block_of(P), k) } ((0 <= k) && (k < len(block_of(P)))) ==> acc(loc(block_of(P), k).<f>)`; `(P.d_int ==> RANGE(P.v_int))` becomes the same quantifier over `loc(block_of(P), k)` (the text of `block_conj` with a counted view).
- **B. the rows before each `f_free__N(X)`**: the `len(block_of(X)) == 1` row is removed; the per-cell `!((perm(X.v_int) != write) || (perm(X.d_int) != write))` row becomes TWO marked range rows (one per field, `assert G ==> (forall k ... acc(loc(block_of(X), k).f))`: Silicon reports them as `insufficient.permission`, shown in the partly-owned file below); the range row becomes the quantified range row. The token, offset, liveness rows stay (as built: token row BEFORE the offset row, `block_rows` comment L9101).
- **C. a heap loop place, per holder H with the snapshot ghosts kv/kd/vs/ds and its guard G** (record 0065 item 19 + 0059 item 8):
  - **f2** ("form 2 literal"): the snapshots are replaced by two marked entry rows (full permission over `[0, len(block_of(H)))`), `label lhq_<h>` before the `while`; the invariant line `acc(H.v, kv) && acc(H.d, kd)` becomes two full-permission quantified lines; flags-kept (`old[lhq](flag) ==> flag`), range-under-flag, and values-kept (only when a store through any cell field or a call is in the body) become quantified; the back-edge `if (...) { assert false }` row becomes two marked rows plus the quantified conjunct asserts. `lv`/`tok` lines unchanged.
  - **f2f** ("fractional"): as f2, but the places carry amounts: `kv := perm(loc(block_of(H), 0).v_int)`, `kd` likewise; `acc(loc(block_of(H), k).v_int, kv)`; the three conjuncts guarded as today (`kd > none`, `none < kv < write`, `kv > none && kd > none`). The two-holder dedup guard `(q != p)` is written `(block_of(q) != block_of(p))` (see finding F3).
  - **f2q**: f2f plus the ONE-OBJECT malloc view itself written as an n == 1 block (`len == 1` kept, cell permissions and `flag ==> range` quantified over `[0, len(block_of(res)))`; `mk_mallocq.py`). The calloc view of `heap_calloc_int` is not rewritten (its zero line has another shape): that file's f2q equals its f2f.
- NOT changed in any form: the one-object `malloc` view of f2 and f2f (item 16: "today's one-object forms" stay), the plain `*p` accesses inside loops (`v_p.v_int` with the `loc` form NOT written: tried on the one failing file, `s53/f2l/`, same result, see F4), the leak, token, liveness and owner carriers.

## 3. Timing table (CPU-s, min of 3; 4 jobs; one prover)

Ratio = form 2 variant / form 1, raw (floor included).

| file | f1 | f2 | ratio | f2f | ratio | f2q | ratio | result of the three against f1 |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| heap_call_results_many | 10.02 | 16.21 | 1.62 | 16.34 | 1.63 | 22.07 | 2.20 | same |
| heap_calloc_int | 3.80 | 4.05 | 1.07 | 4.41 | 1.16 | 4.25 | 1.12 | same |
| heap_leak_paths | 4.30 | 4.79 | 1.12 | 4.73 | 1.10 | 5.14 | 1.20 | same |
| heap_loop_alias_assigned | 4.37 | 5.28 | 1.21 | 5.28 | 1.21 | 5.50 | 1.26 | same |
| heap_loop_alias_cell | 4.34 | 5.22 | 1.20 | 5.90 | 1.36 | 5.74 | 1.32 | same |
| heap_loop_carry_and_free | 7.51 | 10.06 | 1.34 | 10.10 | 1.34 | 10.83 | 1.44 | same |
| heap_loop_cell_and_block | 4.52 | 5.27 | 1.17 | 5.60 | 1.24 | 5.83 | 1.29 | same |
| heap_loop_local | 3.79 | 4.71 | 1.25 | 4.52 | 1.19 | 4.91 | 1.30 | same |
| heap_loop_param_atoms | 106.92 | 109.18 | 1.02 | 109.45 | 1.02 | 112.59 | 1.05 | same |
| heap_loop_param_cursor | 8.08 | 8.55 | 1.06 | 12.22 | 1.51 | 12.34 | 1.53 | **f2: ERR 79 insufficient.permission, 114 assertion.false; f2f, f2q: ERR 120 assertion.false** |
| heap_loop_param_reset | 4.99 | 5.69 | 1.14 | 6.24 | 1.25 | 6.10 | 1.22 | **f2: ERR 78 insufficient.permission** |
| heap_loop_param_two_blocks | 6.20 | 8.54 | 1.38 | 9.17 | 1.48 | 9.43 | 1.52 | **f2: ERR 105 insufficient.permission** |
| heap_loop_two_blocks | 4.62 | 5.56 | 1.20 | 6.13 | 1.33 | 6.08 | 1.32 | same |
| heap_malloc_free | 4.37 | 4.46 | 1.02 | 4.55 | 1.04 | 4.83 | 1.11 | same |
| heap_malloc_implicit | 4.44 | 5.74 | 1.29 | 5.41 | 1.22 | 5.50 | 1.24 | same |
| heap_must_init_block | 3.95 | 4.21 | 1.07 | 4.36 | 1.10 | 4.07 | 1.03 | same |
| heap_pick_held_member | 5.47 | 6.13 | 1.12 | 6.01 | 1.10 | 6.42 | 1.17 | same |
| heap_pick_live | 4.77 | 5.40 | 1.13 | 5.74 | 1.20 | 6.02 | 1.26 | same |
| heap_ref_to_uninit_param | 4.35 | 4.32 | 0.99 | 4.34 | 1.00 | 4.27 | 0.98 | same |
| heap_seq_distinct | 4.08 | 4.69 | 1.15 | 4.70 | 1.15 | 4.75 | 1.16 | same |
| malloc_explicit (vlibc) | 3.67 | 4.42 | 1.20 | 4.24 | 1.15 | 4.30 | 1.17 | same |
| tut_heap_cell | 4.33 | 4.64 | 1.07 | 4.84 | 1.12 | 4.66 | 1.08 | same |

"same" = both verified, identical verdict. The ERR rows are verdict differences: the form-2 file fails where form 1 verifies (a finding, section 5).

**Totals** (sum of the per-file minima):

| over | f1 | f2 | f2f | f2q |
|---|---:|---:|---:|---:|
| 22 files, raw | 212.9 | 237.1 (+11.4 %) | 244.3 (+14.7 %) | 255.6 (+20.1 %) |
| 22 files, net of 2.72 per run | 153.0 | 177.3 (+15.8 %) | 184.4 (+20.5 %) | 195.8 (+27.9 %) |
| 21 files without heap_loop_param_atoms (106.9 s in form 1, a one-file outlier), raw | 106.0 | 127.9 (+20.7 %) | 134.8 (+27.2 %) | 143.0 (+35.0 %) |
| the same, net | 48.8 | 70.8 (+45.0 %) | 77.7 (+59.1 %) | 85.9 (+75.9 %) |

Files more than 1.25x slower than form 1 (raw): f2 4, f2f 7, f2q 10 (worst: heap_call_results_many x1.62 / x1.63 / x2.20; with the floor taken off x1.85 / x1.86 / x2.65). Net of the floor, heap_loop_local alone is x1.87 in f2 and the tiny programs are 1.0 to 1.9x.

**The decision rule** (form 2 wins only if its total is at least 15 % LOWER and no file is more than 1.25x slower; otherwise form 1): form 2 is HIGHER by 11 to 20 % raw in every variant, and 4 to 10 files exceed 1.25x. **The rule gives form 1**, for all three form-2 variants and with or without the outlier. (Not a close call: no variant is within 25 percentage points of the 15 % lower bar.)

Context for the orchestrator (numbers, not a recommendation): the cost is where the paper (question 454) said it would be, quantified permissions. The 36-free file pays the most (each quantified marked row is an exhale of two quantified chunks per free), the one-object loop places pay a flat 15 to 35 %. The 107 s in `heap_loop_param_atoms` is a form-1 cost already (the quantified forms leave it at 99 to 113 s): it is an `owns`-atom program, not a heap-array one.

## 4. Rows (a), (b), (d), (e): programs, outcomes, rows

All under `s53/hand/`, generated by `gen_a.py` (one set of text helpers, so every program carries the same rows), `.vpr` files with `// expect:` lines that the generator computes from the `//FAIL` marker; **every outcome below equals its `expect:` lines exactly** (line AND Silicon reason; compared programmatically for each file, `MATCH`). CPU is the first run, 4 jobs, one prover (floor 2.72 included).

The counted view (item 16) is `f_malloc_n_int(n)`: `requires 0 <= n`, `len(block_of(res)) == n`, the token, the liveness cell, `forall k in [0, n)` for `acc(v_int)`, `acc(d_int)` and `d_int ==> range`; no flag values (malloc). The free views are length-generic (item 17); one per pointee type (`f_free_int`, `f_free_long`). The caller's text is the emitted shape of `heap_malloc_free` (null test, liveness assert, conversion and product rows for the count).

| file | what | expected | actual | failing row (file:line) | CPU-s |
|---|---|---|---|---|---:|
| a_ok.vpr | `arr_free(n)`; `arr_rw(n)` (`p[0] = 7`, `p[n-1] = 9`, read back `p[0]`, free); `mixed(n)`: array of `int`, a one-object `int` block (today's one-object view), a one-object `long` block, all freed in one unit | verifies | verified | none | 6.40 |
| a_fail_double_free | `free(p)` twice | one row | 1 error `assertion.false` | L63: the token row of the second free | 3.68 |
| a_fail_free_plus1 | `free(p + 1)` | one row | 1 error `assertion.false` | L60: the offset row (`offset_of(q) == 0`); the token row passed (T6) | 4.53 |
| a_fail_partly_owned | slot 1 given away to a `requires acc(q.v_int) && acc(q.d_int)` callee, then `free(p)` | one row | 1 error `insufficient.permission` | L62: the marked range row for `v_int` | 4.63 |
| a_fail_use_after_free | `free(p); p[1] = 0` (T1) | one row | 1 error `assertion.false` | L65: the write's permission row (the bounds row passed) | 4.39 |
| a_fail_use_after_free_one | the one-object twin: `free(q); *q = 0` | one row | 1 error `assertion.false` | L59: the permission row | 4.49 |
| a_fail_leak | no `free` | the end-of-method token row | 1 error `assertion.false` | L58: `assert forperm t: Ref [t.tok] :: false` | 4.15 |

**Row (b), vacuity (a stop rule; NOT triggered).** `b_vac.vpr`: 3 methods (the ok programs) x 6 places each (method start; before the counted call; after the counted call; after each `free`; the end of the row before `goto l_end`; after `label l_end`) = **18 clones, one `assert false` each: all 18 reported** (`assertion.false` at exactly the 18 lines in the file's `expect:` header; the verdict lists 18 errors, none missing). `e_vac_loops.vpr` (row (e)'s two ok programs, an `assert false` at the loop body start, after the loop, after the free): **6 of 6 reported**. CPU 11.74 and 6.88. So neither the counted view, the free view, the loop place nor the one-object views are inconsistent (no vacuous region found). Not probed: the trusted contracts of `calloc` (row (c) not run), a vacuity probe at each `ensures` of the counted view in isolation (the clone `after_call` sits right after the call).

**Row (d), sequencing** (rule: record 0028 item 13, range form; the registration is `block_cells` at `lower.cpp` L16867 for a `requires` block site):

| file | program | expected | actual | CPU-s |
|---|---|---|---|---:|
| d_seq_fail.vpr | `p[1] + (free(p), 0)`: the read of `p[1]` then the free's rows, then `assert G ==> !(block_of(t) == block_of(p) && offset_of(p) <= offset_of(t) && offset_of(t) < offset_of(p) + len(block_of(p)))` (range disjointness, `range_disjoint` L13744) | fails at the `unsequenced` row | 1 error `assertion.false` at L97 = that row | 4.92 |
| d_seq_twin_ok.vpr | `p[1] + (free(q), 0)`, `q` another block | verifies | verified | 5.22 |
| **d_seq_t2_first_slot_only.vpr** | T2 SHOWN: the same program as d_seq_fail with the free's cells registered through the first slot only (`t != p`, the per-cell registration of today) | the unsound variant | **verified (wrongly)** | 5.41 |

So the range registration is what keeps the `unsequenced` row: with the cell registration of today and n slots, `p[1] + (free(p), 0)` verifies (T2, unsound). **The file's header says `// expect: verified`: it is evidence, not a test to move to tests/viper-smoke as a must-verify; if kept, give it a name saying so.**

**Row (e), loops over an array block** (the place is item 19's: `s53/hand/e_*.vpr`, text the f2f loop place at full permission; token/liveness carriers as today; the owner version carries the emitted `held`/`tv` ghosts, the owner value row at the `malloc` result, the `held == (p != null)` invariant, the entry and back-edge `held` rows and the `held` leak row):

| file | program | expected | actual | failing row | CPU-s |
|---|---|---|---|---|---:|
| e_loop_local.vpr | local holder: `p = malloc(n*4)`, loop `p[i] = i` for `i < n`, free | verifies < 30 s | verified | none | 4.86 |
| e_loop_local_leak.vpr | no free | leak row | 1 error L99 `assertion.false` | the `forperm t [t.tok]` row | 5.42 |
| e_loop_local_kept.vpr | `take(&p[i])` in the body (the slot is given away) | marked row | 1 error L81 `insufficient.permission` | the back-edge marked row for `v_int` ("an iteration ends without the permission it began with") | 5.14 |
| e_loop_owner.vpr | the same through a `CERASTES_OWNING` local | verifies < 30 s | verified | none | 4.96 |
| e_loop_owner_leak.vpr | no free | leak row | 1 error L113 `assertion.false` | the owner's `held` leak row | 5.17 |
| e_loop_owner_kept.vpr | slot given away | marked row | 1 error L99 `insufficient.permission` | the back-edge marked row | 5.25 |

Rows **(c) and (f): NOT RUN** (calloc's zero line at a symbolic `n` and the `__wf` stack overflow; heap arrays of structures) as ordered: M8 by the re-plan.

## 5. Findings that matter for H1 (as built against the record)

**F1. Record 0065 item 19's loop place is not enough on its own: full-permission marked entry rows fail on three existing programs** (`heap_loop_param_reset` L78, `heap_loop_param_cursor` L79, `heap_loop_param_two_blocks` L105: `insufficient.permission` at the new entry row). These loops hold a pointer PARAMETER (`cerastes_live(t)` or none) whose block cells the function does not own; form 1's snapshot ghosts (`kv := perm(H.v_int)`: the amount is 0 there) make the place trivially hold. A range place for such a holder must carry the amount as well (my f2f does: one amount per field, snapshotted at slot 0: a guess at a design, and `acc(..., kv)` for `kv == none` is trivially true) or form 2 refuses 3 of 22 existing programs. Fail closed (false alarms on correct programs), not unsound.

**F2. Silicon verdict differences that stay in the best variant** (f2f, f2q): `heap_loop_param_cursor` still fails at L120 (`assertion.false`: the write `*t = i` after `t = p` in the body, `perm(v_t.v_int) != write`), and the `loc(block_of(t), offset_of(t))` form of the access (file `f2l/heap_loop_param_cursor.vpr`) gives the same error, and so does reading the amount from the pointer instead of slot 0. I did NOT find the cause (hypothesis, unproven: two holders, `t`'s entry value an arbitrary pointer that may share the fresh block, the aliased branch carries `p`'s cell under `t`'s place with amount `kv_h0`; one-cell places have no such sum). It would need the orchestrator's decision whether to chase it: form 1 has no such problem. Fail closed.

**F3. The dedup guard of two holders is by pointer today (`(q != p)`); a range place needs it by block** (`block_of(q) != block_of(p)`, the shape of the token and liveness lines). With the pointer guard the same program fails `insufficient.permission` at the invariant of the second holder (first f2f run of heap_loop_param_cursor: error L100). Applies to every loop that holds two pointers of one type.

**F4. Plain `v_p.v_int` accesses against a quantified chunk verified in 21 of 22 programs** (f2/f2f/f2q all keep the one-object accesses as they are; Silicon resolves them, because malloc's ensures gives `p == loc(block_of(p), offset_of(p))` and offset 0). The access form of an n-slot unit (`loc(block_of(p), offset_of(p) + i)` with the bounds row) is what the counted programs (a), (e) use and they verify; so H1 need not rewrite one-object accesses (it did not help `cursor` either).

**F5. f2q (a one-object malloc view written as an n == 1 quantified block) is the most expensive** (+20 % raw total, x2.20 on the 36-free file) and its extra cost buys nothing here: item 16 already keeps the one-object view as it is. Not a candidate.

**F6. `heap_calloc_int`'s calloc view cannot be rewritten by my script** (zero-line shape): 1 of the 22 f2q files equals f2f. The count of `calloc`'s quantified zero line is row (c): not run.

**Traps T1 to T9, where each lives (as built) and what I saw.**

| trap | where | evidence from this spike |
|---|---|---|
| T1 (unsound) | the free view's contract is built by `block_conj` (lower.cpp L8862) from `block_cells` (L8743), its call-site rows by `block_rows` (L9078-9200: the `block_lens` internal row at about L9161 and the per-cell `may_write` rows right after it (the `for` over `block_cells` at L9162); line numbers of this table are read from the file, +-5) | a_fail_use_after_free fails at the permission row once the view is length-generic; I did NOT build the counterexample (n-slot `len` with today's one-cell free view) as a file, so "unsound if missed" rests on the record, not on my run |
| T2 (unsound) | `block_cells(site, ptr, true)` at L16867 registers each leaf cell as one place with no count (the array parts at L16885 get `count`) | **shown**: d_seq_t2_first_slot_only verifies wrongly, d_seq_fail with the range registration fails at its row |
| T3 | `heap_views_` (encode.cpp L22079, lookup L22113), keyed by (routine, pointee) | read only; not exercised |
| T4 | `allocation_view` (encode.cpp L22199) | read only; the counted view of this spike takes `n` as a parameter and `len == n`; a view without that threading has an unconstrained length (not tested) |
| T5 | `loop_token_exemption` (lower.cpp L26795) and the owner value rows (the `if (!((t != null) ==> ((offset_of(t) == 0) && (perm(tok) == write)))) { assert false }` text I reproduced in e_loop_owner) | e_loop_owner verifies; the interior-pointer owner twin was not written |
| T6 | `tok_slot` (L8788) ignores the offset; the offset row catches it | **shown**: a_fail_free_plus1 fails at the offset row only, the token row passes |
| T7 | `flag_follows` (L28045, and its use at L28025/L28294) | not read, not exercised |
| T8 | `block_lens` (L8797): the `len == 1` internal row of `block_rows` and of `block_conj`/`block_pure` | form 2 deletes the row at a free; every other site (owner carriers, uncounted `owns_block`) keeps it: unchanged here, not tested |
| T9 | the count's arithmetic: the caller text asserts `0 <= n` and `n*4 <= 18446744073709551615` before the counted call | not examined further |

## 6. Differences between the as-built lowering and the record's text that matter for H1

1. Item 17 says "the token and offset rows as today": as built the order is token, then offset, then liveness equation, liveness permission, lengths, cells (comment at L9101); `e2_double_free_fail.vpr` has the offset row first. The spike's rows follow the as-built order; both orders give one failing row for `free(p + 1)` and for a double free.
2. Item 19 does not say that the range place's entry rows are not enough for a holder without cell permission (F1), nor that the two-holder guard must be by block (F3).
3. In the Viper the free "call-site rows" are asserts in the CALLER before the call, and the trusted view is the callee's `requires`: for form 2 both must change together (A and B above), a view that is generic with call-site rows that are not (or the reverse) gives `call.precondition` (internal) from Silicon's own check.
4. A quantified marked row under a guard (`assert (!(p == null)) ==> (forall k ... acc(...))`) is accepted by Silicon and reported as `insufficient.permission` (a_fail_partly_owned); `lint_viper.py` was not run on any hand file (it admits quantifier shapes by list; the hand files are not emitted by the tool).

## 7. Files (all absolute under /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/s5/s53/)

- `mk_uniform.py` (f1 to f2; `--frac` f2f; `--locform`), `mk_mallocq.py` (f2q), `gen_a.py` (all hand files), `time_silicon.py`, `analyse.py`; `sample.txt`, `cand.txt` (the 306-file candidate scan).
- `f1/` (22 emitted copies), `f2/`, `f2f/`, `f2q/` (generated), `f2l/` (the `cursor` experiments), `final.json`/`final.txt`/`final.log` (the timing stretch), `floor.vpr`/`floor.json`, `t0..t6.*` (the earlier single passes: t1 is the 8-job pass whose numbers are NOT in the tables).
- `hand/`: a_ok, a_fail_{double_free,free_plus1,partly_owned,use_after_free,use_after_free_one,leak}, b_vac, d_seq_{fail,twin_ok,t2_first_slot_only}, e_loop_{local,owner}{,_leak,_kept}, e_vac_loops. The row (a) to (e) programs may move into `tests/viper-smoke/memory/` later (the `// expect:` lines are in the files; `d_seq_t2_first_slot_only` as noted).

## 8. Questions for the orchestrator (none blocks)

1. **Soundness status of what I saw: fail closed.** F1, F2, F3 are false alarms of a form-2 build, not proofs of wrong programs. The only unsound shape I produced is `d_seq_t2_first_slot_only.vpr` (T2), which is the hazard the record already names; it is NOT a defect of the as-built code (fail closed today behind the size check).
2. With form 1 chosen by the rule, H1's loop place for an array-allocated type still needs F1 and F3 answered (amounts for a holder that owns nothing; the guard by block). What I would do: keep form 1's per-cell snapshot places for every type that is not array-allocated and give the array-allocated type the f2f text (amounts and block-level guard), and run the S53 sample again on that mixed H1 build before declaring it equal to form 1 elsewhere. Say if you want a mixed-unit measurement (a unit with an array-allocated `int` and a one-object block of a type that is not: the part of the sample that has one program shaped so is `a_ok.vpr`'s `mixed` at 6.40 CPU-s; there is no form-1 twin for it, it needs the counted view).
3. Is the 15 %/1.25x rule to be applied to the raw or the net-of-floor totals? Both give form 1 by a wide margin; I report both.
4. `heap_loop_param_cursor` under f2f/f2q (F2): I stopped at the cap of effort per file, not of time; if form 2 were ever revisited this is the open item (hypothesis not tested).
