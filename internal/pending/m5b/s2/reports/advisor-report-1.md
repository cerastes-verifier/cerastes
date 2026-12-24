# Advisor report 1 (M5b session 2, question 1020)

**Verdict: build the fix, but not as worded: rule (i) and the coordinator's later candidate each leave a route open, and (i) as worded would refuse every contract that names `INT64_C`.** Settled 2 (Q1, Q4); the owner's 1 (Q3, answered); not determined 1 (Q2).

## Q1. The rule
- **Soundness:** fails closed in the form below. Unsound as proposed (route 1 of Q2 stays open).
- **Ruling: settled.** Keep (i)'s breadth (no data flow: not (ii), not (iii)), every macro of any origin, with three changes:
  1. **Scope.** The rule applies to an invocation of a differing `<cerastes.h>` macro whose outermost invocation is another macro. Exempt: an annotation that is its own outermost invocation, and everything inside an outermost invocation of a `<cerastes.h>` macro whose native definition uses no parameter (the nine contract macros, `CERASTES_OWNING_N`, `CERASTES_GHOST`, `CERASTES_LEMMA`): natively that text is never expanded. `cerastes_unfolding` is not exempt (its `e` survives natively).
  2. **(a) as proposed:** a macro invoked within that outermost invocation has `__VA_OPT__`, `#` or `##` in a replacement list. No exemption for `__VA_OPT__(,)`.
  3. **(b) the name route, decided on text:** the name of a function-like macro (any origin, annotation macros included) occurs, in the outermost invocation's program text or in the replacement list of any macro invoked within it, other than directly before a `(` in that same text.
  Refused at the annotation, at the last gate and only when nothing else was reported, so existing rejection pins keep their one error.
- **Why.**
  - Without change 1, `CERASTES_REQUIRES(x < INT64_C(5))` and every lemma with a contract are "one outermost invocation that holds an annotation and a `##` macro". The standard lemma form puts `CERASTES_REQUIRES` inside `CERASTES_LEMMA(...)` (`tests/annotations/lemma_wrapped_define_l.c:7-11`).
  - The coordinator's candidate for (b) fails in three places: "the token before it" (route 1 of Q2: the name comes from a replacement list), "of the program" (a system macro's name does as well), and "was not invoked there" if read from the records (route 2 of Q2: the name has a record).
- **Existing tests that bind the form** (invariant 1; all `expect: verified`): `tests/annotations/lemma_wrapped_define_l.c`, `lemma_wrapped_id.c` and `lemma_wrapped_define_w.c`. The last one's `#define W CERASTES_LEMMA` is a bare function-like name under (b). Keep it by reading an object-like macro whose whole list is one such name as that macro (then exempt by change 1). If any existing `expect:` line, Viper or map changes, that item is the owner's.
- **The alternative:** refuse every annotation inside any other macro. It is simpler and closes the same routes, but it flips those three tests and refuses every user wrapper (`#define NONNULL(p) CERASTES_REQUIRES(p != NULL)`).
- **Agrees with the caller:** partly. (i) over (ii) and (iii): yes. The wording: no.

## Q2. Is the class closed?
- **Soundness:** unsound in principle after the fix; I know no open case once Q1's form is built.
- **Ruling: not determined.** There is no proof. My argument is first divergence: the two token streams agree but for the annotation until something reads its content or its absence. Routes the brief misses:
  1. **A prevented invocation whose text never reaches the parser** (the old is-empty idiom). The grammar is not involved. `#define F(...) , 2`, `#define SECOND(a, b, ...) b`, `#define X(...) SECOND(__VA_ARGS__, 1, 1)`, `#define PROBE(...) X(F __VA_ARGS__ ())`, then `return PROBE(CERASTES_CHECK(1));`. Natively `F ()` is invoked and the result is 2; for cerastes `F [[...]] ()` is dropped by `SECOND` and the result is 1. By reading, not run.
  2. **`cerastes_unfolding` after a rescan** (b1's shape): `ID(COUNT cerastes_unfolding(P, e))` invokes `COUNT` in both readings, with one argument natively and two for cerastes. Today only the `pure` body rule stops it.
  3. **The records for an argument read from the text after an expansion:** `#define LATER OPT`, `LATER(CERASTES_CHECK(1))`, and the same with `#define RP )`. If the annotation is recorded as its own root, change 1's exemption lets it through. Not probed. T-P (c) shows the parents are wrong, and `src/backend/macro_channel.cpp:868-872` says an operand read after a root's expansion is a root of its own.
  4. **Directive lines:** `#if 0 OPT(CERASTES_CHECK(1))` is true for cerastes and false natively. The new check must not inherit the `#if` exemption (`root_is_in_if_directive`). Cheaper: refuse any differing macro invoked on a directive line.
  5. **The list of differing macros:** take every macro `<cerastes.h>` defines, less a named list of those with one definition (`cerastes_old`, `cerastes_old_value`, `cerastes_seq*`, the guard), with a self-test against the header. Object-like ones count (`CERASTES_OWNING`, `_UNINIT`, `_MUST_INIT`, `_REF_TO_UNINIT`, `_NOT_INVALIDATING`, `_PURE`, `_PREDICATE`).
  6. **For the audit:** can `revert_macro_invocation_record` remove the record of an expansion that took effect? Does a `-D` macro's list reach (a) and (b)?
- **Stated, not closed by this rule:** a program's own `#ifdef __CERASTES__` wrapper (record 0011 item 4: differs on purpose). The reverse direction (arguments only cerastes expands) is `__COUNTER__`'s and `_Pragma`'s existing refusals, and Part P's.
- **The alternative:** call it closed. The lasting fix is to compare the two readings (preprocess again with `CERASTES_ATTRIBUTES_` off, compare the tokens outside attributes). Its home (M8, with handoff §5's "two readings") is the owner's.
- **Agrees with the caller:** no. The grammar argument fails twice: your e6, and route 1.

## Q3. Where and when
- **Soundness:** (a) closes a known unsound form; (b) would leave it open on `main`.
- **Ruling: the owner's, answered (a)** by your message. I did not see his words: log them in `internal/questions.md`.
- **What (a) owes on `q1020-main`:**
  - record 0011 item 4 gets its sub-item before code (invariant 6), written away from lines `m4.7` edits;
  - a must-verify and a must-fail test for each of (a), (b), the two exemptions and routes 1 to 4 (invariant 2);
  - the page (`verifying.adoc`) with tested examples and the listed over-refusals (invariant 8);
  - one audit round;
  - the differential against `main`'s build (regeneration, rejections with raw texts): no existing test changes;
  - the full `scripts/check.sh` after the last code change, before the owner merges;
  - a deviation in the status entry, and the form in handoff §5 until `main` holds the fix;
  - M4.7 and S12 told (they merge `main`).
- **The alternative:** (b), a known wrong "verified" left on `main` until the pin move.
- **Agrees with the caller:** yes.

## Q4. T-P and T-I
- **Soundness:** T-P fails closed (the chain lists more, never fewer). T-I: no soundness content in your decision; cerastes refuses the constants (record 0011 item 4 (c)).
- **Ruling: settled, no objection to either.**
  - T-P: A to D stand. The new field of `a_source_line_modif` is "not IL" on the report's word; Audit P confirms it (the plan's stop rule on IL layout).
  - T-I: no fork commit for `u`/`U`/`u8` constants is right (a fork change of which branch stock EDG takes is outside the part). The Part U draft needs the reproduction on unmodified upstream first; the report says it was not run.
- **The alternative:** T-I's option (a), an unplanned change of meaning in the fork with no consumer in cerastes.
- **Agrees with the caller:** yes.

## Checked
- Read: the brief, the state log, `orch/prev/` a1 to e6 and `c3.vpr`, `c7.vpr`, `table-TP.md`, both lane reports, `include/cerastes.h:54-90,155-161,334-354`, record 0011 item 4, plan §4 and §8, handoff §4, §5 and §8, the standing rule (`internal/questions.md:31-43`), the head of `macro_channel.cpp`, the six must-verify wrapper tests.
- Unverified: the Silicon results of c3 to c7 and d3, and that e6 is accepted (your word); the owner's answer.
- I ran no cerastes: my standing limits bar `cerastes verify`, the no-prover hook included. Route 1 is by reading the standard's rescan rules.

## Needs
1. Route 1 as a file, verified on the old computer and built natively (expected: verified, native 2).
2. `cerastes-fe.sh --il_display` of route 3's two shapes and of `lemma_wrapped_define_w.c`: the root of the inner annotation's record.
3. `#if 0 OPT(CERASTES_CHECK(1))` with `#else`: what cerastes does today.
4. On the fix: the differential of Q3, before the audit.
