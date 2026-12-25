# il-analyst-2, report 1: why many calls on one list do not end

**Outcome: diagnosed. Two different causes of exponential growth, both in how Silicon takes rows the lowering writes, neither in a contract or in one Z3 query. No fix built, no file of the repository changed.**
Binary: `$S/frozen/base/cerastes` (ddb338ea0a); sources cited in `$S/base-wt`. All under `$S/il-analyst-2/slow/` (`S=build/m4.7/s8`; `times.txt` has every run). Every hand-edited `.vpr` is a **timing** measurement and proves nothing about a program.

## For internal/notes/m4.8.md

**Many calls on one list (diagnosed in M4.7 session 8; `build/m4.7/s8/il-analyst-2-report-1.md`).** Seconds in Silicon, `main` only, n calls:

| n | 1 | 2 | 4 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|----|
| `push(&head, i)` | 4.2 | 3.6 | 3.3 | 9.1 | 19 | 69 | 259 | >300 |
| `push(n, i)` over `*n` | - | 2.7 | 3.6 | 8.8 | 22 | 83 | not measured | not measured |
| `head = push(head, i)` | 2.4 | 2.3 | 2.7 | 4.0 | - | 10.5 | - | 47 |

- **By reference and over `*n`:** the lent liveness amount is written inline, `perm(lvloc(..).lv) / 2` (`lower.cpp:20185-20186`). Silicon puts that sum into the term of the chunk, so the chunk's permission term has 4 copies of the last one after each call (largest prover command 5, 21, 83, 333 kB at n = 3..6). Z3 replays the whole n = 6 log in 0.3 s (Silicon: 7 s): the cost is Silicon's terms.
- **By value:** the no-op `if (t__k == v_head__0) { }` after each call (result against a pointer argument, `lower.cpp:21016`, 0037 item 3) is two paths: 8, 32, 128 ends of `main` at n = 4, 6, 8.
- **Smallest change (by reference):** bind every cell site's amount to a `Perm` local (`lower.cpp:20186`: `bind(am, ..)` always, as array parts do). No change to what is proved (a name for the same value). The three 10-call programs: >290 s to 7 to 9 s (hand-edited Viper). Touches the Viper of every lending call and two lint rules.
- **It leaves a factor 2 per call** (Silicon writes `(P - min(P, a)) + a` and does not cancel): 16 calls 170 s. Constant terms need the chunk renamed after the call (`exhale`/`inhale` of the held amount: an `inhale-ok`) or a literal amount where the caller holds `write`.
- **By value:** narrowing or removing the result-against-argument split (no-op, so never unsound; may lose a proof: 816 of 16082 emitted programs have one; needs a corpus run). `--moreJoins 2` also removes the cost, for every program; `1` does not.

## 1. The families [R]
`gen.py` (same prelude as `internal/pending/m4.7/s5/slow/`): `ref_n` (`push(&head, i)`, item 17), `val_n` (`head = push(head, i)`), `place_n` (`push(n, i)` in a function that holds `nodes(*n)`). Emitted with the frozen base through `--cerastes_verify_selftest=silicon_timeout`. Run: the driver's Silicon arguments (`--numberOfParallelVerifiers 16 --exhaleMode=2`), plus `--includeMethods <main>`, through `memrun` (`run.sh`), one of my runs at a time. JVM `MaxHeapSize` in that scope: 3 GB (`-XX:+PrintFlagsFinal`).

Rows per call in the method (linear in every family):

| family | lines of the method (n = 1, 2, 10) | lines per call | assert | call | if | inhale/exhale |
|---|---|---|---|---|---|---|
| ref | 71, 88, 224 | 17 | 16 | 1 | 0 | 0 (2 `exhale` at return) |
| place | 45, 63, 207 | 18 | 17 | 1 | 0 | 0 |
| val | 44, 55, 143 | 11 | 7 | 1 | 1 (empty) | 0 |

All runs (wall seconds / peak MB of the scope, java+z3 / 1-minute load at start; `verified` unless said):
- ref 1..10: 4.2/730/12, 3.6/786/12, 3.1/716/12, 3.3/1000/12, 5.9/1328/11, 9.1/2513/11, 19.4/3223/12, 68.7/3657/14 (again: 47.6/-/3), 259/3851/21, stopped at 300/3864/19.
- place 1..8: 5.7/750/63, 2.7/727/2, 7.2/747/61, 3.6/1142/2, 11.4/1557/61, 8.8/2909/2, 21.6/3393/2, 82.9/3802/2. n = 9: I stopped it at 175 s under load 62 to 78. n = 10: not run.
- val 1..10: 2.4/721/4, 2.3/685/4, 6.9/703/63, 2.7/713/4, 8.9/731/64, 4.0/839/4, 15.9/952/65, 10.5/1083/4, 51.9/1265/66, 46.8/1409/4.
Loads above 30 are other agents' runs: those seconds are inflated two to three times.

The original 10-call programs: >290 s is `test-mutator-g-report-2.md` lines 10-12 (not re-run by me at exhale mode 2; `ref_10` above passed 300 s). `local7` 5.6 s, `heap7` 24.1 s re-measured.

## 2. Where the time goes [R unless said]
Silicon options used: `--includeMethods`, `--proverLogFile`, `--moreJoins`, `--exhaleMode=0`; sizes by `cmds.py` (comments dropped), branches by the log's comments.

**By reference.** No forking to speak of: `check-sat` in `main`'s log is linear (about 87 per call). The terms are not:

| n | 3 | 4 | 5 | 6 |
|---|---|---|---|---|
| `main`'s log, MB | 0.71 | 1.90 | 6.50 | 26.35 |
| largest SMT command, chars | 5029 | 20645 | 83109 | 332965 |

The first statement kind whose text jumps is the call itself, `f_push__3(v_head__0, k, perm(lvloc(block_of(v_head__0)).lv) / 2)` (`attrib.py log_ref_6`: 0.04, 0.06, 0.095, 0.26, 1.0, 4.5 MB for calls 1 to 6); then the rows that name `perm(lvloc(..))`. Seconds jump at call 6 to 7.
The largest command is a permission term of `(min ...)`, `(+ (- ...))` and `(ite (= (lvloc<Ref> ..) ..) ..)`: Silicon's `perm` is a sum of `ite` over all chunks of `lv`.
`z3 -smt2 -st` on the whole logs: 0.07, 0.12, 0.27 s at n = 4, 5, 6 against Silicon walls of 3.5, 4.4, 7.1 s (434 answers at n = 6). Not replayed above n = 6, so "the larger n spend their time in Silicon's term work (and its 3 GB heap)" is [I].

**By value.** Terms are constant (largest 886 chars at n = 4, 6, 8); paths are not: ends of `main` 8, 32, 128 and `check-sat` 308, 1268, 5108 at n = 4, 6, 8; without the empty `if`s 5, 7, 9 and 117, 192, 279. `val_10` without them: 3.1 s (46.8 with), `val_20`: 7.1 s (load 30).

**Over `*n`** is the by-reference cause: largest command 31813 and 511813 chars at n = 4 and 6; with the amount named 2580 and 6317.

**A third, small factor.** Each by-reference call also leaves one dead path alive to the method's end (n + 1 ends of `main`): the callee's `ensures` inhales `v != null ==> acc(lv(v))` before `v != null`. With the guard removed by hand and a literal amount, n = 20: 21 ends to 1, 13.1 s to 10.2 s. Quadratic, not worth a change.

## 3. Which rows, one family at a time (n = 8, by reference; load 2 to 6) [R]

| variant | s |
|---|---|
| unchanged | 47.6 |
| item 16's separation row removed | 46.7 |
| held and liveness rows removed (30 lines) | 37.2 (fewer rows that each rebuild the term) |
| the cell's rows removed (68 lines) | 47.6 |
| the measure rows removed | 49.3 |
| the leak rows at the end removed | 48.0 |
| the four amount rows removed (the call keeps its argument) | 50.1 |
| **the amount a fresh `Perm` named by one `inhale`** | **4.8** |
| **the amount a `Perm` local assigned once** | **4.9** |
| **the amount the literal `1/2`** | **4.0** |

`main` of these programs has no `kv_` snapshot and no framing row (`grep` 0): not measured. The "ghost argument" is the amount.

The original programs with only `main`'s amounts named (by the `inhale` form; load 2): `local7` 5.6 to 3.8, `heap7` 24.1 to 4.4, `combined.c` 7.5, `local10` 7.6, `heap10` 8.3 s (the last three did not end in 290 s). The assignment form: `combined.c` 7.7, `heap10` 8.6 s.

## 4. The change, what it touches, what is left

**A. Name the amount (recommended first).** `lower.cpp:20186` `amounts.push_back(site_has_arrays(*x.site) || ss.size() > n ? bind(am, low::LType::Perm) : am);` binds always. Why it works: Silicon gives the assigned value a fresh symbol (`Executor.scala`, `ssaifyRhs`, whose comment names this blow-up, Silicon issue 328), so the chunk arithmetic holds a name, not the sum.
- What is proved: unchanged [I]: the local holds the value the argument held; the four amount rows and the call name it. No assumption added. **No corpus run**, so no verdict is shown to stay.
- Touches: that line; the position map gets the assignment's row; the Viper of every call that lends (2618 of 16082 programs of `$S/base/vpr` have a call with an inline `perm(..) / N` argument); `lint_viper.py`: on the bound form written by hand (`bindlike.py` on `combined.vpr`) two rules refuse: "`Perm` local `amt__1` is assigned `perm(..) / 2`: a snapshot is ... never arithmetic" (decision 0038 item 9) and "the row of the cell's whole permission ... does not stand before the separation row" (0076 item 16; the walk stops at the assignment). The other complaints of that run are the stale position map. VIR self-test cases and goldens: not counted.
- Left over: the term still doubles per call: `PermPlus(PermMinus(P, PermMin(P, a)), a)` is not simplified (`Terms.scala:1451` cancels only `(x - y) + y` with the same `y`; `ChunkSupporter.scala:179` writes the `min`). Largest command 6449, 25649, 102453 at n = 6, 8, 10; n = 10 7.0 s, n = 16 170 s (load 13), n = 20 over 200 s (load 26).

**B. Constant terms (if 14 or more calls must end).** Either (i) after the call `h := perm(lv); exhale acc(lv, h); inhale acc(lv, h)`: largest command 1892 chars at n = 6 and 10 [R]; it writes an `inhale` (invariant 4) and the lint would have to accept it; or (ii) lend a literal fraction where the caller is shown to hold the cell at `write` (1892 chars at n = 20, 13 s): the row `perm >= a` still asserts it, so a wrong choice fails closed; it does not help a caller that holds `amt_0` of the cell (`push(n, i)`) [I, not measured].

**C. By value.** The split is `if (r == x) { }`, a hint; removing it cannot make a wrong program verify [I], it can turn a proof into "cerastes bug"/permission failure where Silicon needed it (0037 item 3, 0040 item 2). Narrowing needs a rule and a corpus run (816 of 16082 programs have the line). `--moreJoins 2`: `val_10` 72 s to 4.5 s (same load ~28), `--moreJoins 1` 98 s; a Silicon flag over every program, verdicts not checked. `--exhaleMode=0` does not help: with the amount named the terms have the same sizes; without, `ref_8` 66 s, and `ref_10`, `combined`, `val_10` passed 90 s (load 22 to 35).

## Not determined
Verdicts of the corpus under A, B or C; per-query times; the Silicon/GC share above n = 6; `place` at n = 9, 10 and its curve with the amount named beyond n = 6; whether `heap10`'s extra cost over `local10` is only the larger term; the `nodes_filter` call inside a callee (its amounts were not edited: only `main`'s).
