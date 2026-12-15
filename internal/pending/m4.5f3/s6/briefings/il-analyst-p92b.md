# A fresh il-analyst, M4.5f3 session 6: probe P92b (P92's follow-up; about 75 minutes)

Read first: `build/m4.5f3/s6/briefings/common.md` (rules; they bind you), then `build/m4.5f3/s6/briefings/il-analyst-p92.md`
(P92's briefing: the goal, the files, the tools), then P92's final report `build/m4.5f3/s6/il-analyst-p92-report-2.md`
(all of it) and its state file `build/m4.5f3/s6/il-analyst-p92-state.md`. Reuse P92's scratch `build/m4.5f3/s6/p92/`
(its wrapper `inc/cerastes.h`, `fe.sh`, `ilx.py`, `classes.py`, `today.sh`, its probes); write your own files under
`build/m4.5f3/s6/p92b/`. Role name: `il-analyst-p92b`. **Your files:** nothing in `src/`, `tests/`, `scripts/`,
`doc/`, `include/`. **Machine share:** 2 verifier runs (only Task 3 needs Silicon). The edg-backend is building in
the same worktree now and then (`flock build/m4.5f3/build.lock`): for every run use the **frozen** base binaries
`build/m4.5f3/s6/frozen/base/` (`cerastes`, `cerastes-fe`, `cerastes-fe.sh`), not `build/`.

## Why

P92 found a positive identification for every use but one: a **copy** of the class is not a call. Because the class is
empty, EDG sometimes folds a copy into an `enk_constant`/`dik_constant` of kind `ck_aggregate` whose only link to its
source is `constant.expr`, a field EDG documents as "for front end use only" that may be NULL (`local_expr_ref`), and
P92 could not say when that shape appears (P92 report 2, row 2c). If the reader had to trust `.expr` and it ever named
the wrong source, a wrong program could verify. The plan's P92 table wants "a trivial copy that names its routine".
Find out whether the header can make that literally true.

## Task 1: can the header remove shape (b)? (the main task)

Two header variants of P92's `class-block.txt`, each probed with P92's copy probes (`p2_copies`, `p7_copyforms`,
`p8_fold`, `p6_ghost`, `p9_emptyarg`, and every place shape (b) appeared: `p + p`, a `const` local, `l = p`
initialization, every `return` of a local or parameter, by-value arguments, ghost locals and ghost assignments):
- **(V1)** the copy constructor and copy assignment **declared by the header and never defined** (`seq(const seq&)
  noexcept;`, `seq& operator=(const seq&) noexcept;`, and decide about the move members: declared or suppressed; say
  which and why). Expected: every copy becomes a `dik_constructor`/call naming the header's routine (row 1 literally),
  and an assignment a call of the header's `operator=`. Note: the class then has a user-provided copy constructor, so
  it is no longer trivially copyable: check what that changes (by-value parameters, `return` elision, temporaries).
- **(V2)** the class with **one data member** (and the copy members implicit), e.g. a public member of type
  `cerastes_seq(T)` in a reserved name: does emptiness cause the folding? Does any copy still fold to `ck_aggregate`?
For each variant, all of: (i) the IL of every copy (shapes, routine named, any `ck_aggregate` left: there must be
none for row 1); (ii) the fork's ghost-local class rule at today's pin accepts a ghost local and a lemma parameter of
the class (record 0074 FP's session-2 note: the fork refuses a ghost local of a class unless it is trivial: P92 found
today's `cerastes-ghost` error on ghost locals of the class, so say exactly which error each variant gets and whether
it is the fork's rule or the reader's); (iii) the harness's native C++20 flags (`scripts/run_tests.py` about line
2165: `-Wall -Wextra -Wpedantic -Werror`; watch `-Wdeprecated-copy`, `-Wunused-private-field`), compile, link and run
with g++ and clang++ (P92's `native_all.cpp`); (iv) P92's 18 null-constant results unchanged. Recommend one variant
(or neither) with the evidence.

## Task 2: if shape (b) survives in the variant you recommend, is `.expr` per use?

Fold two different sources of one class type in one function and across functions (`p + q` and `q + p`, two `const`
locals of different values, two `return`s of different locals in one function, two functions each returning its own
local) and check that each constant node is distinct and its `.expr` names its own source. A shared constant node, a
NULL `.expr` or a wrong source is the failure to look for: report it plainly.

## Task 3: `back()` and `last(n)` in the C spelling (Silicon; the frozen base binary)

Record 0074 item 12 defines `back()` as `s[size() - 1]` and `last(n)` as `_drop(s, size() - n)` with the row `n <=
size()`; item 11 sets `len_exact` only for a direct comparison operand, a measure, or the index or count of `_at`,
`_take`, `_drop` (so `size() - 1` is arithmetic: item 6 gives the length a `conversion` row there). Write C23 files
with `cerastes_seq_at(s, cerastes_seq_len(s) - 1)` and `cerastes_seq_drop(s, cerastes_seq_len(s) - n)` in a `check`
and in a `pure` function's `ensures`, (a) with no stated length bound, (b) with `cerastes_seq_len(s) >= 1` (resp. `n <=
cerastes_seq_len(s)`), (c) with also `cerastes_seq_len(s) < 1000000`; run `frozen/base/cerastes verify` on each (one
at a time) and record every error: category, line, text. This tells the edg-backend whether the class's `back()` and
`last(n)` can be read into existing VIR shapes (a `SeqLen` under arithmetic gets its `conversion` row) with rows a user
can discharge, and what the twins expect.

## Task 4: P92's two inferences, measured

(a) `cerastes_seq_concat(s.c_seq(), c)`, `cerastes_seq_take(s.c_seq(), 1)`, `cerastes_seq_at(s.c_seq(), 0)` in a
contract and in a `pure` body: what does today's R4a pass (`annotation_checks.cpp`, record 0074 item 2's excusal of
the `typeof` copies) report? (a member call inside the macro's `__typeof__` copy). (b) Is the real header's class
template (and its member and variable templates) exempt from the reader's template refusal (`encode.cpp` about lines
38853 to 38863, `in_verified_file`)? A wrapper header is not the real one: to measure it, use a copy of the whole
worktree's `include/` in your scratch with the class block added, and the frozen `cerastes` with `--cerastes_header`
or whatever option `verify_config.cpp` reads the header's path from (read `src/driver/verify_config.cpp` about line
148 and `verify_main.cpp` about line 661 to find out); if no option exists, say so and give your reading [I].

## Report

`build/m4.5f3/s6/il-analyst-p92b-report-1.md` (and the hand-back): per task, the facts [R] with file and line in
your outputs, then your recommendation: the variant, whether row 1 of the P92 table now holds literally, and the
final class block text (formatted with the pinned clang-format as P92 did). Time box: 75 minutes; report what you
have at 75 minutes.
