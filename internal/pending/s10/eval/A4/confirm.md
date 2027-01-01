# Confirmation of area A4 (heap, aggregates, predicates, strings), S10 session 1

Target: the frozen build (16b59a7724), share `confirm4`, width 2. Programs, logs and bench output: this directory
(`cyc fa st al sq pr u3 he h2 x h13r`, `out/`, `*.log`; `cmp.py <log> -v` lists, for each run, the functions with an error).
Forty programs of mine; most hold several functions: a function named `*_bad` holds one false claim or one error, `*_ok` is its
right twin. "Match" means: every `_bad` function is reported, in its own lines, and no `_ok` function is.
**No finding: no wrong program and no false claim verified in either mode.** The evaluator's "no finding" stands.

## 1. What was not run

### The cycle of `pure` functions through `cerastes_forall` (H25's rest): held, and not by the reading order
The evaluator's explanation (the order of reading) is **wrong**. `application()` refuses every call of a function while a
quantifier's body is read (`src/backend/encode.cpp` 21106: `cx_.forall != nullptr` -> `call_in_annotation`), before it asks whether
the callee is `pure`, and the body is read again at every `cerastes_forall` (`forall_site_read`, 39956; no cache). A quantified
function with a contract is refused too. The lowered form is checked a second time (`src/vir/check.cpp` 16515: "an application of a
`pure` function under a quantifier's binder"). So a quantified function has no outgoing edge, and `pure_edges_` needs none. The rule
is on the annotations page ("It may not call a function") and pinned by `tests/memory/negative/forall_reject_e_call.c`.

| Program | Order or path | c23 and c++20 |
|---|---|---|
| `cyc/c1_h_first_applied.c` | the quantified function has a contract, is applied directly first; allz defined last | refused (`unsupported_annotation`, L8) |
| `cyc/c2_contract_late.c` | allz declared without a contract, h defined, the contract comes with the definition | refused (`call_in_annotation`, L13) |
| `cyc/c3_three.c` | h -> mid -> allz -> forall(h) | refused (`call_in_annotation`, L8) |
| `cyc/c4_three_ensures.c` | no quantifier: body -> body -> `ensures`, three functions, redeclared | refused (three errors, item 10) |
| `cyc/c5_requires.c` | through a quantified `requires` | refused (`call_in_annotation`, L6) |
| `cyc/c6_lemma_forall.c` | lemmas whose `ensures` is a quantifier: same argument, a range one short, a rising measure; a right twin | `termination`, `postcondition`, `termination` (+ `overflow`); the twin is not reported |
| `cyc/c7_pred_clause.c` | a predicate's value clause that the getter's false `ensures` could lean on | `postcondition` at the getter |
| `cyc/c8_getter_same.c` | a getter that applies itself without unfolding | refused (`pure_function`) |
| `cyc/c9_ring.c` | a predicate that holds for no finite list: its getter proves `r == 7 && r == 8`; two callers try to build one (a node that is its own next; two nodes in a ring) | `permission` at both folds: the false fact cannot be reached |

Not tried: a measure as the closing edge (an application in a `decreases` is refused by rule, but for a getter: encode.cpp 21137 ff).

### H29 (a value clause false at a fold): held
`pr/pr1_clause.c` (match, 5 bad: count clause, value clause, the second node changed inside, a callee that says nothing of the
value, the head's own value; `fold` / `postcondition`), `pr/pr2_walk.c` (match, 2 bad: a `CERASTES_KEEPS` walk, where cerastes
closes the passed node itself: `fold`, `invariant-preserved`), `pr/pr3_use.c` (the run is an ASan witness: `a[50]` of two; `precondition` at the second
`push`; the read `a[m->value]` after the unfold rests on the clause and is rightly not reported), `pr/pr5_reference.c` (match, 3 bad:
a list by reference). A relation between a node's value and the next one's (a sorted list) is refused: `pr/pr4_sorted.c`
(`cerastes-predicate`); a clause compares a getter with a constant only.

### H31 (`cerastes_forall` outside its range, over a write): held
`fa/f1_arrays.c` (10 bad), `f2_loops.c` (6), `f3_members.c` (7), `f4_pure_requires.c` (5), `f5_member_count.c` (4): 32 false claims, all
reported in both modes, no right twin reported. They cover: one past the range, a direct write, an alias, a callee (whole array and
part of it), an empty range, a bound variable changed later, a second quantifier of the same function, another array, an offset; a
loop without the fact, a skipped element, a `break`, a write behind the front, `found || forall` where found is true; a member
switched on, a write through a member's address, `cerastes_old`, a neighbour fact one too far, a global written by a callee, a
quantified variable of type `unsigned char` used at index 299; a `pure` function with a quantified `requires` applied without it, with
a shorter one and after a write; the negated quantifier; a count read from memory (`s->top`) that is raised.

### H17 (an `owns_string` callee stores at, before or past the terminator): held
`st/st1_callee.c` (match, 7 bad: through an alias on one path, past the end, a zero before the end, two loops, lending the plain
range with and without the terminator; `postcondition`, `out-of-bounds`), `st/st2_caller.c` (match, 8 bad: the caller breaks the
terminator, trusts a character, reads past the length, uses a string that was not given back, passes one buffer twice or
overlapping, a `const` array, puts a zero in front).

### H32 (sequence operations out of range): held
`sq/sq1_ops.c` (match, 15 bad), `sq/sq2_class.cpp` (c++20, match, 7 bad). An index outside gives no value: each `at`, `take` and `drop`
out of range is `out-of-bounds` at the operation (`overflow` for `back()` and `last(n)`), also where the claim would be true for any value
(`at(s, 7) == at(s, 7)`), under a short circuit whose guard is one short, in a `pure` body, an `ensures`, a lemma and a ghost local.

### H22 (the allocator mix): held
`al/al1_mix.c` (c23, match, 7 bad: both directions, `vlibc_calloc`, a pointer that may be either, a parameter block, handing over, a
result; `invalid-free`, `permission`), `al/al2_member.c` (c23, match, 2 bad: an owning member, a folded block). In c++20 both are refused
(`vlibc_malloc` creates no C++ object, record 0050 item 7), so this row is c23 only.

## 2. Ten "held" lines
| Line | Does the program test the line, and would it show the fault? | Variant that was missing, now run | Verdict |
|---|---|---|---|
| H05 | In part: three of four are refused for their form; only `h05d_list_tern.c` reaches the leak row | `he/h05_leaks.c` (4 bad: two lists in and one out, a null result on one path, another predicate of the same structure given back, a block under a guard that is handed back only where the guard holds), `he/h05_owning.c` (2 bad: nodes owned through members); a guarded list of `owning` nodes in an `ensures` is refused | held, now on the row itself |
| H07 | Yes (`noreturn`); both are the simplest shape | `he/h07_noreturn.c` (4 `noreturn`: one path, GNU spelling, through a callee that returns, a loop that ends; and a false `ensures`), `he/h07_recursion.c` (two that only call each other: refused, `missing_decreases`), `he/h07_redeclared.c` (attribute on the declaration only: `noreturn`, ASan witness) | held |
| H09 | Yes. Recomputed from its output: x2 92 of 92, c++20 31 of 31, x3 78 of 79 (`lit_macro_user_header_wrong.c` not measured), categories and lines equal the `expect:` lines, a `predicate` in every Viper text | twelve of my files with the same predicate appended (`x/`, c23): 88 false claims, all reported, no twin reported | held |
| H13 | Yes; the twin shows the rule is not vacuous | `h2/h13_strncpy.c` (3 bad: the count equal to the length, an older terminator behind the copy so the length is not the short one, a source of unknown length) | held |
| H18 | Not as worded: in 16 of 18 programs the error stands AT the copy (every member must hold a value), so no flag ever travels. The fault cannot occur through a copy, and the cost is on the page (`memory.adoc` 428: C allows such a copy) | `h2/h18_flags.c` (4 bad: the copy on one branch, in a loop under a condition, an element at a variable index, a nested array of structures) | held; the line should say "a partly written structure cannot be copied" |
| H21 | Yes | `h2/h21_free.c` (9 bad: `&s->y`, `p + k`, a moved pointer, a local, a global, twice on one path, the pointer's value after `free` (`lifetime`), in a loop, `p->next` after `free`); `p + 1 - 1` is freed rightly | held |
| H25 | Yes; `o_pure_recursion_same.c` is the clean one (`c_unbounded.c` has three errors). Its remark on the `forall` cycle is wrong, see 1 | `h2/h25_measures.c` (6 bad, each `termination`: a call in the call's argument, a rising measure, one that falls below zero, a sequence that does not get shorter, a call behind `&&`, two components the wrong way round) | held |
| H33 | Yes, for writes to locals | `h2/h33_inner.c` (7 bad: reads and a heap object, a row pointer, a negative inner index, a matrix parameter, a walk from one element's array into the next, a pointer two past the end, a global) | held |
| H41 | Five of nine; `pf1`, `pf4`, `pf8`, `pf9` are refused for their form and test nothing | `h2/h41_pure.c` (7 bad: an alias, a promise after a write, a recursive function over a range, a callee over a part, a loop) | held |
| H47 | Yes | `h2/h47_inside.c` (4 bad), `h2/h47_owning.c` (2 bad: a member's address of a node that a callee may free) | held |

## 3. Fail closed: the counted heap array (`programs/pc/u3_counted_fill_ok.c`)
The program is right (ASan clean, `n * sizeof(int)` cannot wrap for `n <= 100`, every element is written before `p[n - 1]` is read). It is
reported because its invariant is only `i <= n`: a loop that writes the allocation forgets its elements. **An invariant that verifies
it exists and is on the Memory page** ("Arrays on the heap": "its invariant says what it wrote ... with a quantifier", example
`heap_array_fill_sum.c`; test `tests/memory/heap_array_fill_read.c`): `i <= n && cerastes_forall(zeroed, p, i)`. A quantifier that reads `p[k]`
carries "has a value" with it, also when it says nothing of the value (`p[k] >= INT_MIN`). `u3/u3a_forall.c`, both modes: the two right
functions are not reported; the twins that skip an element or leave by `break` are `uninitialized`. So the ledger's line ("no invariant
form was found that carries the flags") is wrong: it is a missing invariant, on record, not a gap. The listed false alarm at
`memory.adoc` 627 is another case (an array inside a structure from `malloc`).

## 4. Seen on the way (none unsound)
- Wrong message, minor: a call of a `pure` function in the body of a quantified function prints "only `cerastes::old` and `pure` functions can be
  called here" (`cyc/c3_three.c`, L8), at the clause that holds the quantifier; the callee is `pure`, the reason is the quantifier.
  The tag is decided and pinned (`forall_reject_e_call.c`); the sentence is the defect.
- Slow: `strncpy` from a string parameter into a local buffer and then `strlen`, one function a file: 114 s (`h13r/only_ok.c`, verified, lint
  clean) and 128 s (`h13r/only_bad.c`, `out-of-bounds`); both in one file (`h2/h13_forced.c`): **not measured** (the 6 GB limit after 879 s, c23; its
  c++20 run was not repeated). The page warns of about a minute for a function and says to split files. A user's default limit is 300 s, so he gets no answer there.
- `&n->next->value` over owning nodes is a listed false alarm (`memory.adoc` 3779); `h2/h47_owning.c` was rewritten around it.

## What was not checked
- Native runs: only for `cyc`, `fa/f1-f3`, `sq`, `pr1-pr3`, `he`; nothing that is wrong verified, so no witness was needed.
- The `x/` programs (a predicate appended) in c23 only. `al/` is c23 only by rule. `h13r/` in c23 only.
- H34 (`f__wf` facts), H36 and H38 were not asked and stay "not reached".
- `cyc/c6`, `c7`, `c9` are the only cycles that reached Silicon; the others are refused by the front half, as the rule intends.
- Two batches of mine were ended by my own outer `timeout` (TERM: `f4` c++20, `c9`/`pr5` c23) and were run again in full; the lines above are of the full runs.
