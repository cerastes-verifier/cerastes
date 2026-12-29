# Audit CL (Opus, read only): the lint's rules for a count read from memory (M4.5e3 Part A1)

Audited: `S/a1-wt/scripts/lint_viper.py` blob 6136b86774 (unchanged at the end). Oracle: 27a4e52605's lint. Line numbers below are that file's unless named. Work: `S/auditor-cl/`: `bad/` wrong programs, `emb/` their real text
(frozen driver c1), `pl/` planted text with maps and Silicon output, `leg/` + `eml/` legal programs, `h.py` + `p*.py` the plants, `bat.log` the battery. "Clean" = no message that the unplanted text does not have. All plants are single faults in REAL text. The unplanted programs were run in c23 only; "both modes" of a Silicon result speaks of the planted text.

## Verdict: NOT CLEAN. 3 blocking, 5 should-fix, 5 notes.

## Blocking (planted fault, lints clean, the wrong program then verifies, on no list of limits)

**B1. A `check`'s local may be stale across the assignment of a local variable.** `_STILL_LINE_RE` (21462) takes every `x := ..` as "changes no heap", and the test at 21559 asks nothing else. But `V` and the rows name locals (`v_q__3`, `v_n__2`).
| program | edit | new / oracle | Silicon before -> after |
|---|---|---|---|
| `e1.c`: `q = p; q = r; CHECK(forall(nonneg, a, q->top))` | the binding with its three rows moved above `v_q__3 := v_r__1` (early) | clean / clean, c23 and c++20 | 1 error -> **0 errors** (both modes) |
| `e12.c` `two`: two checks, `q = r` between | the second check's rows use the first's local (`x_stale_local` of rules.md section 2, with a pointer assignment for the store) | clean / not asked, both modes | `two`'s error -> **gone** (c23) |
| `e12.c` `sum`: `n = 3; CHECK(forall(nonneg, a, p->top + n))` | the binding with its rows moved above `v_n__2 := 3` | clean / not asked, both modes | `sum`'s error -> **gone** (c23) |
Fix: between the binding and its last row admit an assignment only of a name that neither V nor a row of the group reads (or rules.md R3.2 as written: the binding directly before the group).

**B2. The argument's flag row may be missing where an earlier `check` has the same text about another object.** The backward scan for the rows (21570) crosses the same assignments.
`e2b.c`: `CHECK(forall(flagged, a, q->on)); q = &y; CHECK(forall(flagged, a, q->on))`, `y.on` uninitialized. Edit: the second check's `assert loc(member(v_q__3, 0), 0).d_bool` dropped. New clean, oracle clean, both modes.
Silicon: 1 error (that row) -> **0 errors**, both modes.
The scan also crosses a value-returning CALL (`t__7 := f_g__0(..)`): only the forward test (21560) knows `method_names`. `e3.c`, same edit after the call: clean. No wrong program found for that half (the callee's `ensures` gives an initialized object); same fix.
Fix: stop the scan at an assignment of a name that V reads and at any method call.

**B3. A loop clause's flag line may be missing when the quantifier is the loop's FIRST clause.** 21439-21440 count every `invariant` line that is no clause as a flag line if it reads `L.d_..`; the loop's own place row
`(kd > none && ds) ==> L.d_bool` (category `internal`) does, wherever the place has the read's own text: a local structure's member, a local whose address is taken, a global. (A parameter's place is `p_..`, its read `v_..`: refused.)
| program | edit | new | Silicon |
|---|---|---|---|
| `e10.c`: `INVARIANT(forall(flagged, a, st.on) && 0 <= i ..)`, `st.on` uninitialized | the one `uninitialized` flag line dropped | clean, both modes | 1 error -> **0 errors**, both modes |
| `e11.c`: the same with `bool on; bool* pon = &on` | the same | clean, both modes | 1 error -> **0 errors** (c23) |
This is also item (5) of the briefing: the battery's own `fq-arg-loop-flag` survives on both files (`battery2.py`), and is on no list. The must-fail test `forall_argument_reads_uninit_wrong.c` has a plain clause first, so it is no carrier for this form.
Fix: count only lines the map calls `uninitialized` (or of the form `[prior ==>] (T ? L.d : false)`); add e10 or e11 as a fixture.

## Should fix

**S1. R5 tests the first arm's condition only** (21672; the loop at 21676 compares the arms' reads, never their tests), though its docstring says "the test is of L". `e6.c` (loop, count `*n`, places `*m`, `*n`, `a[0..3]`): the second arm's
`v_n__2 == p_n__2` changed to `v_m__1 == p_n__2`, or to `v_n__2 == p_m__1`, wherever it stands before a value read: clean in both modes. Silicon 1 error -> **0 errors** (first edit both modes, second c23). Not blocking only because item 11 already lists
"that a read stands behind its own membership and is not its dummy". The first edit is one line to catch (each arm's tested locations must hold L); the second stays a limit and needs a carrier.

**S2. R4's framing rows: a row that lists L as a PLACE stands for L's own row** (21455, `read in c`). For a count in a global or a local structure, the class row and every other read's row name it. `e5s.c` (`gs.top`, held only under `c`): both of its framing
rows dropped, new and oracle clean; `e9.c` (`length`): each row dropped alone, clean in both modes, while `p->top`'s are refused. No wrong program verifies: Silicon still gives 4 errors for e5s, since the flag line's own test (`kd > none`) fails.
The rows of another clause serve too (`l6.c`, `p->top`). Fix: ask that L is the framed side (`L ==`, `block_of(L)`) of an unquantified row; else put it on the list.

**S3. The battery cannot see B1 to B3, S1 and S2** (`lint_mutate.py`): `fq-arg-flag-row` and `-perm-row` drop EVERY earlier row of the same text (4796), which assumes what B2 breaks; `-local-early` moves the binding only above its own rows; `-loop-framing`
(4838) knows only `loc(member(X, k), 0)` with a plain X (no `*n`, no global) and drops every row that names it; `-arm` changes reads, never tests; `-perm-row`, `-flag-row`, `-local-early` have no mutant for a compound value (`p->top + 1`, `c ? .. : ..`).

**S4. Legal text refused: a loop with a member array's quantifier that also holds a global scalar.** `l7.c` (`forall(nonneg, p->items, gcnt)` in an invariant), `l1.c` (`gs.items`, `gcnt`): 4 messages each ("the framing row's disjunct `loc(member(v_p__0,1),q0) == loc(GB_gcnt__1(),0) && kv > none` ..
is not the test of the slot against a place this loop holds"). Older cause: the oracle refuses them with a literal count too (`l7lit`, `l1lit`). R2 mended the `f__wf` half (F4) and left the loop half; a global count over a member array in a loop is an A1 program.

**S5. A bound value that no row uses is not looked at** (21544, `continue`). `order.c++20`, `fq-arg-fact-heap` at line 129: the fact reads the heap where it had `t__4`, `t__4` then stands nowhere: clean, on no list. No verdict changes (same state). Fix: refuse a direct read of L
in ANY row of the group behind a binding of L, consequents included. (An unused binding alone is legal: a function may ignore the parameter.)

## Notes
- **N1. One local for two arguments** (`e7.c` `between(p->lo, p->top)`; `e7b.c` `p->top`, `q->top`): clean / clean, Silicon 1 error -> 0 errors. On rules.md's list (L4), but the text proposed for item 11 names only "the `f__wf` ghost; contract, call and return rows": add "a `check`'s rows".
- **N2. The argument's overflow row in a `check`** (`e8.c`, `p->top + 1`) dropped: clean / clean, 1 error -> 0 errors. On the list by item 11's "that it is there at all"; carrier exists (`forall_argument_reads_overflow_wrong.c`, `at_check`). R3's docstring says "its rows": say which two.
- **N3.** A local whose address is taken is read behind `(kv > none ? L.v : 0)` and has the framing row `assert kv > none`; R4 does not ask for it (21452: no `L ==`). Departure 1 names only the local array. Fails closed by the flag line. The narrowing to printed names lost nothing: 78 binder-free
  reads on loop clauses of my texts, none without `__<n>`.
- **N4.** R1 admits `loc(GB_gcnt(), 0).v_bool` (another type's field) and another scalar global in a `requires`: the method holds no permission for the first (by reading, not run), the second is item 11's "root and index are the right ones".
- **N5. More legal text refused, all older** (the oracle refuses the literal-count twin): a result that is a structure pointer (`l3`, `l3b` / `l3lit`); a loop with a global's member array and a global array (`l2` / `l2lit`).

## What held
- Texts as emitted: the 5 `forall_argument_reads_*.c`, `order.c`, `forms1.c` in both modes, `l5`, `l8`, `l9`, `l11` (c23), `l4`, `l6` (both): 0 messages. Forms: `+ * -`, unary `-`, `?:` with a global arm, `&&`, `||`, `bool`, two reads, two arguments, `ga[0]`, `items[k]`,
  a member of a member, a guarded global, the result, a bodiless callee.
- Battery `fq-arg-*` on 12 real texts, 339 mutants: 2 survivors are B3, 1 is S5, all others refused. (e1 11, e7 21, e5s 9, e6 1, e9 23, e10 7, e11 1, e2b 20, l6 62, l5 29, reads_check c++20 77, order c++20 78; the fixtures by the unit test.)
- By hand: a flag or permission row under a foreign guard, `|| true`, or of the other read, for either of two counts: refused (8 of 8). Each `perm`/flag row of a compound value dropped alone (l5, arg_guard, order: 36 rows): refused but for 6 in l5 that an earlier check asks in the same state (legal).
  A binding above a call: refused. Both flag lines of a second loop clause with two counts: refused, both modes. Index 1, an array as a scalar, a class read at a global: refused.
- `QuantifierArgumentReadTests` 15 OK and `FqClassTests.test_every_class_of_a_count_read_from_memory_..` OK, run by me on the final file.

## Not determined
The corpus runs, the byte equality of the fixtures, the whole suites (their runs would settle them); whether a call can hand back an uninitialized count (B2's second half); R2's refusals beyond the unit tests; Silicon on c++20 for e11, e12 and the second edit of S1.
