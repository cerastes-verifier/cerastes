# Audit R10 — soundness auditor report 1 (M4.5f3 session 5)

Snapshot refs/tmp/f3-s5-snap-a = 9445c04f (base bc7b702e). Audit worktree m4.5f3-audit, frozen/a binaries
(cerastes 09b13dfa…). All verdicts below reproduced on frozen/a via `build/cerastes verify … --cerastes_verify_selftest=silicon_timeout`
(Silicon stubbed: rc=3 "did not finish within 0 seconds" == accepted/reaches encoder) and gcc-16/clang-21/g++-16/clang++-21
with `-U__CERASTES__`. No process left running (pgrep clean). I audited R10 only (annotation_checks.cpp / encoding.md / the
lemma tests); the snapshot's doc/ examples and scripts/lint_viper.py changes are another agent's remit and were not audited.

## VERDICT: R10 is SOUND. No blocking finding.

The Audit-L wrong-verification class is closed. R10 performs positive identification of a lemma (it must be the argument of
the header's own `CERASTES_LEMMA`), and the identification cannot be forged. Every acceptance I found is either sound or the
documented fail-safe (verifies but does not build natively); every refusal is sound/fail-closed. R10 adds no Viper and no
inhale/assume/axiom (invariant 4 not implicated; confirmed in the diff and report 3).

## Critical regression reproduced [R]
The exact Audit-L program (`__attribute__((constructor)) CERASTES_LEMMA(void lem… ENSURES(n<=INT_MAX){})`, k01.c/.cpp):
- cerastes ACCEPTS it (reaches the encoder) in C23 and C++20.
- native: COMPILE ERROR in all four compilers — the constructor prefix now binds to the anchor `static_assert(…)`, which
  cannot take an attribute/GNU prefix ("an attribute list cannot appear here" / "expected identifier before 'static_assert'").
In Audit L this same program compiled natively with 0 warnings and exited 2 (wrong). It is now a native compile error:
fail-safe holds. The anchor catches every prefix in BOTH readings (valid prefix → binds to the static_assert in both =
sound; invalid prefix → native error = fail-safe). There is no prefix that reaches the next real declaration natively while
cerastes ignores it, because the anchor's `static_assert(…);` is a complete declaration emitted first in `CERASTES_LEMMA`'s
fixed replacement text.

## Attack coverage (each with a program; [R] = reproduced on frozen/a)

1. Prefix binding / wrappers (briefing attack 1).
   - Direct `CERASTES_LEMMA` (base.c/.cpp), two invocations on one line (w_two.c), wrappers `#define L(...)`,
     `#define W CERASTES_LEMMA`, `ID(CERASTES_LEMMA(G))`, nested `OUTER→INNER→CERASTES_LEMMA`, `__extension__` inside the
     wrapper, lemma at the end of an #included user header with a declaration after the #include (hdr_end.c): all ACCEPTED,
     all sound. [R] In each, the ghost attribute's token still originates in the header's `CERASTES_LEMMA` replacement text,
     so the anchor precedes it in the one expansion in both readings; whatever stands before the wrapper/invocation precedes
     the anchor. Native builds confirmed equivalent for the benign cases: plain `L`, and `__extension__`-through-wrapper
     build clean (`-Wall -Wextra -Werror`) in C23 and C++20. [R]
   - Harmful prefix through a wrapper (`#define L(...) __attribute__((constructor)) CERASTES_LEMMA(__VA_ARGS__)`, w_pfx.c):
     accepted by cerastes, native COMPILE ERROR in all four compilers = fail-safe. [R]

2. Condition (ii) — the anchor as a measured fact (briefing attack 2).
   - `#define static_assert(c,m) int zz; static_assert(c,m)` then `CERASTES_LEMMA` (C and C++): REFUSED with the R10 `ghost`
     error (the assertion's origin moved to the user's #define). [R] (Conservative: this particular form would actually be
     safe natively, but refusing it is fail-closed; the record acknowledges this.)
   - `#define true 1` before a lemma (C++): ACCEPTED; natively the anchor is `static_assert(1,…)`, valid, and the tokens
     before the attribute are identical in both readings. Sound. [R]
   - A user macro that expands to a real `static_assert(1,"x"); [[cerastes::ghost(G)]];` (own_sa.c): REFUSED — the attribute's
     origin is in the USER macro's replacement text, not `CERASTES_LEMMA`'s, so condition (i) fails. Forgery of condition (ii)
     without condition (i) does not help. [R]
   - `#undef`/redefine the anchor to empty, `#undef` the anchor, redefine `CERASTES_LEMMA`: all REFUSED — `annotation_macro_changed`
     protects every `CERASTES_`-prefixed macro against both `#define` AND `#undef`, and R10 `ghost` fires as a second net.
     `#undef CERASTES_LEMMA_ANCHOR_` alone makes EDG reject with #1835 (attribute does not apply). [R]

3. The identification itself (briefing attack 3).
   - Second copy of `<cerastes.h>` at another path: REFUSED — the copy re-#defines `CERASTES_H`, `CERASTES_ATTRIBUTES_`, the
     contract macros, each caught by `annotation_macro_changed`. (R10's own "no LEMMA record at the real path" net is behind
     this; either way fail-closed.) [R]
   - Defining `CERASTES_LEMMA` or `CERASTES_LEMMA_ANCHOR_` before the real include: REFUSED by `annotation_macro_changed`. [R]
   - Header included twice: ACCEPTED (include guard; exactly one macro record). Sound. [R]
   - `#ifdef` inside the `CERASTES_LEMMA` argument: ACCEPTED. UB per the standard (a directive in a macro argument), but this
     predates R10 and is outside its scope; natively the whole argument is discarded (the macro expands to the anchor only).
     Not an R10 regression. [R]
   - Raw `[[cerastes::ghost(…)]]` in non-attribute-declaration positions (on a variable, struct, typedef, function decl,
     enum): REFUSED by EDG #1835. [R]

4. Nothing else changed (briefing attack 4).
   - A raw ghost STATEMENT / ghost local in a block (`[[cerastes::ghost(int g=1)]];`, `CERASTES_GHOST(g=g+1)`) and a raw lemma
     CALL in a block (`[[cerastes::ghost(lem(x))]];`): still ACCEPTED/read as before. R10 only touches file-scope lemmas
     (it lives in `compute_lemma_refusals`, reached only for spec-only routines at file scope). [R]
   - Report 3's "only the four re-expected files differ" spot-checked: the four re-expected files produce the R10 `ghost`
     error at exactly the registered lines (lemma_raw_spelling L8, lemma_file_scope_ghost L9, the two _wrong_ensures twins
     L9/L10). [R]

## Test coverage (invariant 2) [R]
- Must-fail (rejected) for R10: the nine `negative/lemma_reject_unanchored_*` files. Spot-checked raw (@L8), hand_anchor
  (@L8), hand_assert (@L14), ghost_macro (@L9), define_static_assert_cpp — each emits the R10 `ghost` error at the registered
  line. Not vacuous: each of these forms verified (was accepted) before R10, so they genuinely exercise the new rule.
- Must-verify: `lemma_wrapped_define_l/define_w/id.c`, `lemma_prefix_extension.c` (all reach the encoder), plus the 130+
  existing direct `CERASTES_LEMMA` routines (report 2's sweep). Both sides present.
- The four re-expected tests flip verdict (verified→rejected, error→rejected) at the exact registered lines and are
  pre-approved by the owner's answer to handoff question 1. lemma-rows lint testdata is non-empty (not a vacuous golden).

## Notes (non-blocking)
N1 [note]. cerastes verifies programs that no compiler builds (harmful prefix on `CERASTES_LEMMA` or a wrapper, e.g.
   `__attribute__((constructor))`). This is the fail-safe the record names (0074 item 13: "EDG accepts a prefix on a static
   assertion silently … cerastes may verify such a program, which then does not build natively: fail safe"); the precise
   fork fix (refuse a spec-only attribute-declaration carrying a prefix) is explicitly deferred to M5b. Sound (a user cannot
   ship a program that does not compile), but it is a case where a cerastes "verified" is not a buildable program. Already
   documented.
N2 [note]. Over-refusal (conservative/fail-closed, sound): `#define static_assert(c,m) int zz; static_assert(c,m)` and a user
   macro wrapping a genuine static_assert + raw attribute are refused though a couple would be safe. The record acknowledges
   this ("conservative, never accepted wrongly").
N3 [note]. `#ifdef` inside a `CERASTES_LEMMA` argument is accepted (UB preprocessing); pre-existing, outside R10.

## Not determined
- C11/C17 and C++11–C++17 anchor branches (`_Static_assert`, the pre-C++11 typedef). `cerastes verify` only runs c23/c++20,
  so I could not exercise them through the real tool path; report 2 flagged this as unmeasured. To settle: drive the front
  end directly in those modes with the correct `--clang_version`/include flags and repeat the condition-(i)/(ii) checks.
- The non-R10 session-5 changes in the snapshot (doc/ examples, scripts/lint_viper.py +126 / test_lint_viper.py +162) were
  out of this briefing's scope and not audited.
