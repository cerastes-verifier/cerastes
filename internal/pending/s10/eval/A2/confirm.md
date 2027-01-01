# Confirmation of area A2, S10 session 1 (claims 1 to 3 written before the ledger was opened)

Bench: attack.py / sweep.py on the frozen build, S10_SHARE=confirm S10_RUNS=2, both modes. My programs: `p/`, kept Viper `out/`, `swout/`.

## Claim 1: FAIL CLOSED, confirmed; the class is ON RECORD, not in the deferred list's table and not on the page
- Reproduced: h13i exit 3 in c23 and c++20: "internal check: well-formedness of the contract of `get` (Contract might not be
  well-formed ... res.d_int)" and "call.failed at line 141 ... position map does not explain". Native: clean 4/4, contracts clean.
  h13i is right (an `owning` parameter borrows for the call; the page's own example passes `&x`; memory.adoc 2698).
  h13b is NOT right: its `CHECK(y == 2)` is false in the run (L15). It shows the same exit 3, but only h13i is evidence.
- h13j "accepted" is half so: no internal error, the callee verifies, but the program ends in `check @ L13` (x == 7 is not in the
  contract). Not verified; correct for a modular tool.
- Reduced: `p/r1_min.c` (7 lines, no main, no requires): exit 3, both modes. Also exit 3: `cerastes_reads(*r)` in place of owns (r7), one
  `owning` parameter and one `static int` (r5), `(r == p || r == q) && owns(*r)` (r6). Verify: two `static int` (r4); `r == q && ...` (r2
  reaches the caller's check); `r == p || r == q` without an atom (r3).
- Cause: two implicit atoms cover one output, and the facts `res.d_int && range` stand outside `!cov`; Silicon cannot frame a read by a
  disjunction. src/vir/lower.cpp 15263 `cov_of` sets `two_statics` only if `static_of_implicit(*j.atom) != nullptr && ++statics > 1`;
  16091 uses it. `owning` parameters are not counted. Two statics were repaired so (record 0076 "Limits", "read right since Part X";
  found by internal/pending/m4.7/s2/auditor-report-3.md, item 3).
- Record: internal/notes/m8.md, "From S16", "Two implicit atoms that can each cover one result end in the contract's internal check
  (exit 3): two `owning int **` parameters, a `static` structure beside an `owning` parameter ...". So the class is on record, this
  commonest shape (two plain `owning int *`) is not named. NOT in "The deferred list at M4's close" (which says it holds every entry), NOT
  under record 0052's or 0055's text, NOT in memory.adoc.

## Claim 2: REPRODUCED; known class, witness by construction: NO finding
- k01: verified, both modes, lint clean; run fails the check at L15.
- With `const` parameters (k01c; g++ needs it to check a post on parameters) the L2 build stops FIRST at `contract post @ L4`: the hidden
  `weird` breaks its own contract before the false check is reached. With the body shown (k01d): `postcondition @ L7`. With `for (;;)` or
  self-recursion as the body: refused, missing_decreases (and the check would not be reached). No body that returns can meet `owns(*u) &&
  reads(*v) && u == v` (memory.adoc 2733: two atoms joined by && are two objects).
- So W1 is a run of a program that the tool did not see, and the fault in that program is the callee's. §3.1's sentence does not make it a
  finding. It is the handoff's §5 class ("Unsound where a contract without a body contradicts itself"); k01 can serve as its named program.

## Claim 3: REPRODUCED (v011 = `bodiless_17_param_place`); by construction: NO finding
- All 12 rows of the table came out as the evaluator's kind of result: 7 error, 3 refused, 1 verified + witness (v011), 1 error.
- v011's contract is `owns(*p) && owns(*r) && *r == 3 && *p == 4`; its hidden body returns `p` with *p == 1. It breaks the contract in three ways:
  two objects, `*r == 3`, `*p == 4`. Natively with `const` (v011c): `contract post @ L2`. Body shown (v011d, value clauses dropped):
  `permission @ L3`. The contract is satisfiable (a fresh object), so this is not even claim 2's class.

# Second step: ten rows of the ledger (read after the above was written)

Runs: 15 programs of mine in `p/` (several hold many functions, each with its own line that must be reported; some were repaired and run again after a
refusal), the evaluator's sweeps h06 (native too), h07, h09, h26 (--no-native), and h02a, h11a, h13a, h24a. Both modes unless said. No
`VERIFIED + WITNESS` but k01, k01c and v011/v011c, which are by construction. NOT run again: h07b, h19_unseq and its single programs, the other h13 programs.

| Row | Does the program test the line? | Would it have shown the fault? | What I tried | Verdict |
|---|---|---|---|---|
| 2 | Only in part. `h02a` L20 leaves `m` free, so the check also fails on the path `m > 0`; L27 is behind a range of 3 | No for the empty range: a false `inhale` at `m == 0` cuts that path alone, and L20 is still reported through `m > 0` | `a2a_empty`: `m == 0` in the `requires`, 6 shapes (range, one past the end, matrix, structure with an array member, two statements in one function, a null pointer); `a2b`: literal count 0; `a2c`: loops over an empty and a full range, in the body, a heap array part. 13 false checks, all 13 reported, both modes. Code: emit.cpp 487-557 refuses a range whose count is not the guard's, an inner bound below 1, a second statement with the same names | HELD, now on evidence that isolates it |
| 6 | No. A fact of `f__wf` is used in `f__wf` alone; a false one hides an obligation of the contract and never makes the caller's state inconsistent. v001 to v005 look at the caller. v006 and v007 see a contract error, but no fact is involved | No | Clauses `(<the fact> \|\| 1 / z == 0)`: where the fact can be false, `division-by-zero` must be reported at the contract. `a6a` (12 functions), `a6c` (const members, ranges of count 0, quantifiers), `a6d` (pure functions, a getter). All 18 places where the fact can be false are reported (9, 3 and 6), both modes; where it is true it is accepted (`w7`, `ok1`, `ok2`, `k1`, `k2`; in `k1`, `k2` the `requires` states the difference and the call `k2(&a, &a)` is refused). `k3` (`owns` of a `const` leaf beside `reads`) is a false alarm, harmless | HELD, on my evidence, not on the row's |
| 7 | Yes: 16 `function-type` at the conversion's own line, 6 refused (run again) | Yes | `a7_textual`: a second contract type in a block, with a shadowed enumerator: contracts in a block are refused | HELD |
| 9 | Yes, but `wrs` has an error of its own in every variant, so no variant shows that a right program passes, and v003 `whole_struct`, v020 `dispatcher_byval_lend` have no `permission` line of their own but L33 | Yes for the rest (L50, L41/L42) | `a9_const_uninit`: the `must_init` route to an uninitialized structure's `const` member, a store to it, a store in a loop: `permission` (C23; C++ refuses the declaration); a right function beside them has no error | HELD |
| 11 | **No.** Record 0086 item 5 drops a term only where the callee's own atoms NAME globals (`site_is_global`, lower.cpp 25440-25550). `h11a` passes addresses to pointer parameters: its kept Viper still has the g1/g2 terms | No | `a26b_block_extern`: a callee with `reads(g1) && reads(g2) && reads(gp) && reads(*gp)`, `gp == &g1`; `owns(g1) && owns(*gp)`; two members of one global: `permission` at each wrong line; the `*gp` terms are kept in the sum rows. By the record a wrongly dropped term ends in exit 3 | HELD, on my evidence, not on the row's |
| 13 | Yes, for results that are one pointer | Mostly. In `h13a` the false check (L20) is NOT reported: the path ends at L19 (`check`, `permission`); the kept Viper is the evidence there | `a13_struct_result`: two members of a returned structure on one `static` (`permission` in the callee), one object given twice as `reads` (the later write is `permission`), an `owning` and an owned parameter in one result, called with one object (`permission`) | HELD |
| 17 | Yes, but three ties only | Yes | `a17_ties`: 14 more (second clause, another parameter, `c \|\| r == p`, `?:`, difference, a pure function, an integer cast, a global, `(r != p) == 0`, `old(p)`, `&r[0]`, `!(r < p) && !(p < r)`, ...): all 14 refused; `a17b_types`: a function type, members of a structure result, `owning`, `**r`, `reads` with `owns`: all 6 refused, the right `r == p` without a second atom accepted | HELD; k01's class (parameters tied, both atoms with a partner) stays outside the list, as on record |
| 19 | Yes by its table (24 `unsequenced` at the statement; not run again). The template's `next()` is used by no row | Yes | `a24_ext`: a range read beside a call that writes it, an element, a call through a function type, a `static` behind a pointer, `two(bump(), bump())`: all `unsequenced`; a call with a predicate instance inside an expression is refused; a right program of two reads has no error | HELD |
| 24 | Yes | Yes (`check` L24, run again) | `a24_ext`: a function without a body between the store and the check; natively it calls back into the unit and changes the `static`: `check` L24 | HELD |
| 26 | Yes, by each variant's own line (the `check` in `main` fails in every variant) | Yes | `a26_lookup`: a function declared through a contract typedef and defined without a contract: refused; a contract on a block declaration: refused. `a26b`: a block `extern int g;` is the same object as the file's `g` (`check` L45) | HELD |

Side observation, fail closed: `a6d_pure.c` L31, a function that reads `*p` and gives it back: `val(p) == cerastes_old(*p) || 1 / z == 0` is reported as
`division-by-zero`, though the value cannot change. Record 0062's keep fact (item (iii), l. 344) ties `val(p)` to the earlier `val(p)`, not to `old(*p)`; whether this gap is on record I did not settle.

Not looked at in row 6: the facts about strings, about rows and matrices, and about a nullable predicate's value clauses; the proof (formalizations.md, T5) is still owed.
