# Audit A (Fable): Part A, the least statement at calls (M4.5e1f session 1)

Audited: AW = `build/m4.5e1f/s1/a1-wt` at 4d9d16019c (`git -C AW diff 207d71e43d -- src`: `src/viper/emit.cpp`,
`src/vir/lower.cpp`, `src/vir/lowered.h`), record 0081 items 1 to 3 and 7, the frozen binaries `frozen/a1` and
`frozen/base`. 2026-12-27, 00:04Z to 01:16Z. Paths below are under
`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/`; probes under `auditor-a/`
(each run's output and Viper beside its source: `<file>.<a1|base>.<std>.out`, `.vpr`). Line numbers of `src/` are AW's.

## Verdict

**No unsoundness found; nothing BLOCKING.** I could not write a wrong C program that the Part A binary verifies. I
found no state in which a statement that the lowering can build lacks a model, and no path that constrains one
`lm`/`lw` twice. On every probe that does not need the least, the Part A binary prints the base's error lines
exactly. Two SHOULD-FIX: (S1) a wrong program whose function holds two read ranges of one field gets its error 2 to 3
times later than from the base, and one such program gets no verdict in 540 s where the base reports the error in
37 to 46 s (fail closed, exit 3; over the plan's section 5 rule); (S2) three checks the printer does not make on a
statement's names and literals, unreachable from today's one builder, cheap to close before Part C adds a second.

## BLOCKING

None.

## SHOULD-FIX

**S1. Time: a wrong program in a function that holds two read ranges of one field (they may be one block) is
answered much later, once not at all.** Not a soundness matter (a timeout is exit 3, "Silicon did not finish"), but
the user gets no error line where the base gives one, and it is over the plan's section 5 rule (new <= 1.5 x base +
10 s; "still over: a shape keeps the first slot"). The two texts differ only by the statements and the binding
(`diff auditor-a/b2/g2_unk.c.base.c23.vpr auditor-a/b2/g2_unk.c.a1.c23.vpr`: one hunk, base line 254 against a1
lines 254 to 260). Wall seconds of the whole `cerastes verify`, one run at a time, machine load 24 to 48 from other
sessions throughout (absolute times are high; the runs of a pair were minutes apart):

| program | what | base | Part A |
|---|---|---|---|
| `auditor-a/b2/g2_unk.c` | `gunk(p, n, q)` holds `reads_range(p, n)` and `q == NULL \|\| reads_range(q, n)`; `keep_slot(&p[1])`; `peekg(q, n)`; a false check | `check` at L8 in 46 s and 37 s | **no verdict in 240 s (twice) nor in 540 s** (exit 3; `auditor-a/b12/g2_long.out`) |
| `auditor-a/b8/t1_two_ranges.c` | the same without the guard (`peek(q, n)`) | `check` at L8 in 72 s and 64 s | `check` at L8 in 186 s and 141 s |
| `auditor-a/b6/g2p_unk_ok.c` | the first program without the false check | verified, 12 s | verified, 28 s |
| `auditor-a/b10/t1p_two_ranges_ok.c` | the second without the false check | verified, 11 s | verified, 10 s |
| `auditor-a/b8/t2_one_guard.c` | one range under an unknown guard, a false check | not run | `check` at L10 in 12 s |

The correct twins are inside the rule; the wrong twins are not (minima 141 s against 64 s, limit 106 s; no verdict
against 37 s). One range alone is fast whatever its guard. **Not determined: the cause.** My guess, untested: the
inhaled quantifier's trigger `loc(block_of(B), k)` meets the inverse functions of two quantified chunks of one
field whose blocks may be equal, each instance makes a `loc` term that matches again, and a failing `assert` lets
the prover follow that without end. *What would settle it:* the times of the must-fail twins on both binaries (T-S's
table has the verified texts' times only), this shape as a test pair, back to back on a quiet machine; then section
5's choice (the first slot for a lend in a function that holds two read atoms of the field, or the owner's word).

**S2. The printer, the "single writer [that] alone holds these", leaves three things to its one caller**
(`src/viper/emit.cpp`). (a) Line 449 notes `s.name` only. The witness locals `s.targets` (482 to 486, 495 to 498)
are not checked to differ from each other, from `name`, or from another statement's. Two equal targets would make
the witness `RANGE[k := w] && (0 <= w && w < N)` over one local, which has no model where the ranges do not meet.
In one scope Silver refuses the second declaration (`ast/Program.scala` 226, "Duplicate identifier"), so it fails
closed, but by Silver's check, not the printer's. (b) Line 347: an inner bound is accepted when its text does not
start with `-` and is not `"0"`; `"00"` passes and prints `(j < 00)`, an empty inner range under `C > 0`: that path
would be cut. `low::int_lit` (`src/vir/lowered.cpp` 21) takes any text. (c) Lines 366 to 369 and 386 to 392: the
count, the offset operand and the block may be any `Var`; one named `k`, `j` or `l` would be captured by the binder
in the bound and replaced in the witness. **None is reachable from `least_share`** (`src/vir/lower.cpp` 20108 to
20130): the names come from one counter (20113), `N` from `std::to_string` of a non-zero count (6431, 6433, 6445),
base, count and offset are `t__<n>` temporaries or a literal `N` (19993, 19999, 20007, 20056, 20057). Part C and
session 2 add builders (`array_copy_stmt`, loops). Closing the three in `least()` (names of the fixed form over one
number and new in the method; `N` read as a number of at least 1; no operand named as a binder or a witness) is a few
lines and makes the record's sentence true of the printer alone.

## NOTES

1. **Item 1's proof, read against the pinned sources: holds.** (a) A model exists for every statement the printer
   accepts from `least_share`: the guard's count is the range's count by text equality (`least_outer_range`, 360 to
   404), the lower bound is one term in both places, inner bounds are `0 <= x < N`; bound and witness are built from
   the same `range` and `recv` through `witnessed` (303 to 329, 487 to 491), so they cannot differ. The receiver
   plays no part in whether a model exists. (b) `parser/Translator.scala` 198 to 207 moves `var` lines to the
   enclosing `Seqn`; `cfg/silver/CfgGenerator.scala` 201 to 207 writes a `LocalVarDeclStmt` per scoped local at each
   entry; `rules/Executor.scala` 400 to 403 binds a fresh term; `supporters/MethodSupporter.scala` 59 runs the body
   from that graph; `encode.cpp` 47006 to 47012 refuses backward gotos and jumps into a block. Emitted loops are
   `while (true) { ... goto l_brk }` with the condition's rows inside the body
   (`auditor-a/b1/a1_loopcond.c.a1.c23.vpr` 132 to 180); a `switch` is forward gotos in the enclosing braces
   (`auditor-a/b2/g4_switch.c.a1.c23.vpr`). `Fn` is reset per Viper method (`lower.cpp` 36854, 38932, 39478), so
   `nleast` cannot repeat inside one, and the printer refuses a repeat anyway (`emit.cpp` 449; the set is cleared at
   684). (c) `rules/HeapSupporter.scala` 363 to 367 assumes `perm <= write` for each field `perm` term, as the
   record says. I looked for a state of the encoding where that is false of a reachable C execution only among
   literals and read-only globals (`write / (L + 1)` and `write / 2`, record 0075 items 8 and 11 (e)) and found
   none. (d) `lm` stands only in the next binding in every emission I read.
2. **`problem()` stops the run.** `emit.cpp` 933, then `encode.cpp` 53109 to 53117 (sets `internal_inconsistency`
   and returns before `cfg.out.vpr` and `encoded` are set), then `verify_main.cpp` 815 to 820 (exit 3 before
   Silicon). A Silicon error on the unmapped `inhale` line would be a failure too (`report.cpp` 181 to 184). Read,
   not run: no C program of mine makes the printer refuse.
3. **`emit.cpp` is the single writer:** the only string that holds `inhale` or `assume` in `src/`, the self-tests
   apart, is line 499 (and the driver's message table, `silicon_output.cpp` 26).
4. **`uneven`, `in_walk`, `may_be_read_only`: completeness only, as the record says.** Each is read once, in
   `least_here` (`lower.cpp` 20102 to 20105), which only chooses between the statement and today's first slot; both
   are sound. `keeps_share` does not count `owns_block` given back as a read (narrower: today's false alarm stays).
5. **`in_walk` still rests on reading.** Two tries at a kept walk that lends a range were refused by the front end:
   `auditor-a/walk/w1.c` (an array local beside the instance) and `w2.c` (a heap pointer the walk uses), both
   `unsupported_statement`. Were the flag wrong, the statement there would still be sound (item 1).
6. **A stale amount exists and fails closed.** `auditor-a/b9/u2_unseq_keep.c` (`keep_ret(&p[1]) + peek(p, n)`): the
   statements and the binding stand before the keeping call (lines 51 to 57 of the method, the keeping call at 67,
   the lend at 70), as the first slot's `perm` does today; Silicon's precondition at the lend checks the real
   state, and the false check after it is reported. `u1_unseq.c` (the other call takes the slot whole) is
   `unsequenced`.
7. **C++ adds nothing.** References (`unsupported_type`), templates, lambdas, member function calls, and a struct
   with a member function, a constructor or a destructor (`unsupported_declaration`) are refused before the
   lowering (`auditor-a/cpp/c1`, `c3`, `c4`, `c5`, `c7`; `c2` was refused for a mistake of mine in its contract); the
   C probes `b3/l2`, `b3/l4` print the same lines in `c++20`.
8. **Not Part A's:** `auditor-a/b1/a7_offset.c` (four lends in one function, a false check) got no verdict from the
   base in 240 s and `check` from Part A in about 220 s, under load 43. `b1/a6_guard.c` timed out on Part A: one of
   its four functions is S1's.
9. **`auditor-a/b7/q2_pred_parts.c`** (predicate in the program, a leaf with an inner binder, two keeps, a false
   check): base `permission` at L36 in 8 s (question 238's alarm), Part A `check` at L37 in 41 s: the intended
   flip; the 41 s is one run under load.
10. **Outside the snapshot:** the lint, the self-test and `allowed.txt` (record item 7 (1): `kw inhale` enters in
    the commit that emits the first statement, with `lint_least`). The 16 positive and 29 negative `range_least_*`
    tests are in the worktree's index; I ran none of them.
11. **My slip:** my first run used a bare `--keep-vpr`, which wrote `scalars.vpr` and `scalars.vpr.map` into the
    worktree's root (the default path is the working directory). I removed both at 00:07Z; no other file of mine is
    outside `auditor-a/` and this report. Every later run names its path.

## Probes (Part A binary; "same" = the base binary prints the same error lines)

Every false check or broken invariant below stands on a path that passes a least statement with `C > 0`.

| probe | context | result |
|---|---|---|
| `p01/scalars.c` | T-S's scalars shape | verified; base `permission` at L24; my emission is byte for byte `test-mutator/t-s/scalars/scalars.c23.inhale.vpr` |
| `b1/a1_loopcond.c`, `b3/l2_cond_body.c` | lend in a `while` condition; false check after the loop, and in the body | `check`; same |
| `b1/a2_forinc.c`, `b3/l1_forinc_inv.c` | lend in a `for` step with `continue`; invariant broken behind it | `check`; `invariant-preserved`; same |
| `b1/a3_dowhile.c`, `b3/l3_do_inv.c` | lend in a `do` condition | `check`; `invariant-preserved`; same |
| `b1/a4_arms.c` | `&&` arm, both `?:` arms, two lends in one expression, a lend in an argument | four errors; same |
| `b2/g1_null.c` | guard false, count above 0, base `NULL` | `check`; same |
| `b2/g3_zero.c` | literal count 0, count of unknown sign >= 0 | `check`; same |
| `b11/r2_dangling.c` | freed base; a count that may be negative | `permission` twice; same |
| `b2/g4_switch.c`, `b3/l4_goto_switch.c`, `b5/n2_goto.c` | `switch` with fallthrough, forward `goto` over a lend | `check` at each reachable false check; same |
| `b2/g5_rec.c` | the function keeps through its own recursion | `check`; same |
| `b4/m1_loop_keep.c` | keeps on some paths only, lend, in a loop body over a fresh block | `check` at L23 (base: also question 238's `permission` at L22) |
| `b4/m3_literal.c` | a literal holder: the statement before the dividend's binding | `check`; same |
| `b4/m5_parts_guard.c` | array parts of a guarded `reads`, guard true and `NULL` | `check`; same |
| `b5/n1_local.c` | a local array, a lend at `&a[2]` | `check`; same |
| `b5/n3_gone.c` | a slot that is not the first given away whole; lends with and without an offset | `permission` at both wrong lends, none at the correct third; same |
| `b13/s2_string.c` | a string atom after a keep of one character | `check`; same |
| `b11/r1_keep_range.c` | a callee that keeps a share of a sub-range, twice | `check`; same |
| `b9/u1_unseq.c`, `b9/u2_unseq_keep.c` | another call unsequenced with the lend | `unsequenced` (not run on the base); `check`, same |

Refused by the front end, so nothing to test: a range over structures whose leaf has two index steps
(`b4/m2_nested.c`), a matrix range at an offset (`b7/q1_matrix_off.c`), `reads_range` of a global (`b4/m4`), an atom
beside a predicate instance in one contract. `b13/s1_global.c` says nothing (a function with no contract holds no
share of the global: `permission` at the keep in both binaries).

## What I reproduced, and what I did not

Reproduced: the base's `permission` at L24 and the Part A binary's `verified` on T-S's scalars shape, and that
emission's identity with T-S's edited text (1 of the 24); the form of T-S's smoke probes and witness checks and their
Silicon outputs on disk for five shapes (scalars, guarded, matrix, element_array, predicate: read, not re-run);
every source line that the record's item 1 cites (Silver, Silicon, `encode.cpp`, `check.cpp` 3286, `silicon.cpp` 88
to 91).

Not reproduced or not checked: the implementer's printer feed (`il-analyst/least_unit.cpp`; I read the checks
instead); the self-test counts and the 11 changed cases; V-A and `unleast.py` on the corpus; the smoke sweep and the
Silicon set; the other 23 T-S emissions; a witness check of my own; rows, matrices, element atoms and function
pointers (my probes of these were refused or mis-written; the existing tests cover them, and I ran none); the lint
(`lint_least`), `allowed.txt` and the self-test, which are not in the snapshot; T-A's statement that no lowering
copies a call's rows (I rely on the printer's refusal of a repeated number, and saw no repeat in any emission);
Silver's behaviour on one local name in two sibling scopes (not needed: numbers do not repeat in a method); the
cause of S1; Parts C, D, P and Q.

All processes I started have ended.
