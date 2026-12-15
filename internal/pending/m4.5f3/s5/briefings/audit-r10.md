# Audit R10 (M4.5f3 session 5): a lemma is written `CERASTES_LEMMA(...)` and in no other spelling, 45 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write nothing but notes and probes under
`build/m4.5f3/s5/audit-r10/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s5/auditor-report-1.md` (as well as handing it back). At most 3 verifier runs at a time.
Stop every process you start. Time box: 45 minutes (60 at most); lead with the verdict.

**Why.** Session 4's Audit L made a wrong program verify: tokens written before `CERASTES_LEMMA(...)` bound to the ghost
attribute-declaration for cerastes and to the NEXT real declaration for another compiler. The owner's fix (Q-s4-3):
the macro expands, in both readings, to a file-scope static assertion first (the anchor, `CERASTES_LEMMA_ANCHOR_` in
`include/cerastes.h`), so any prefix binds to it. Two spellings without the anchor stayed accepted (the raw
`[[cerastes::ghost(G)]];` and `CERASTES_GHOST(G);` at file scope). **Today the owner chose to refuse them** (handoff
question 1, option (a)). Read record 0074 item 13 whole (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`),
above all its last paragraph, "Superseded in session 5": the rule R10 and its argument, including **why a program's own
macro that wraps `CERASTES_LEMMA` is accepted**.

**What you read** (in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`,
detached at the snapshot named in your spawn message, its `build/` holding `build/m4.5f3/s5/frozen/a/`'s binaries): `git
diff bc7b702e <snapshot> -- src include internal/encoding.md` (R10 in `src/backend/annotation_checks.cpp`,
`compute_lemma_refusals`); the implementer's reports `build/m4.5f3/s5/edg-backend-report-2.md` (the probe: what EDG
records, the macro records, the original positions) and `-3.md` (the build, the proofs); the tests
(`git diff --stat bc7b702e <snapshot> -- tests`, the files named `lemma_reject_unanchored_*`, `lemma_wrapped_*`,
`lemma_prefix_extension*` and the four re-expected files) and `build/m4.5f3/s5/test-mutator-a-report-*.md`.

**The attacks** (each with a program; `build/cerastes verify` in the audit worktree; gcc and clang with
`-U__CERASTES__` in C23 and C++20 where a native build matters):
1. **An accepted lemma whose prefix binds differently in the two readings.** Any route by which the attribute token's
   original position lies in `CERASTES_LEMMA`'s replacement text while something other than the anchor stands between
   a prefix and the attribute: a user macro that wraps the invocation (`#define L(...) PFX CERASTES_LEMMA(__VA_ARGS__)
   SFX`), nested wrappers, `CERASTES_LEMMA` passed as an argument to a function-like macro and invoked there, `#define
   W CERASTES_LEMMA` with tokens from several macros, a lemma at the end of an included header and a declaration after
   the `#include`, two invocations on one line. For each accepted program, show what each reading binds the prefix to.
2. **Condition (ii) of the rule (the anchor's static assertion at the same position).** Redefinitions that change what
   the anchor expands to: `static_assert` or `_Static_assert` as a macro (C23 and C++20), `true` as a macro in C++, a
   program's own static assertion at the same position (another macro that expands to a static assertion and the
   attribute), and anything that makes the anchor's expansion not end a declaration. Is every such program refused, or
   is the binding provably the same?
3. **The identification itself.** A second copy of `<cerastes.h>` (another path), a header that redefines
   `CERASTES_LEMMA` before the real one is included (the macro-change rule should refuse it: check), the header
   included twice, a lemma whose argument holds `#ifdef` (a directive inside a macro argument), and the macro records
   EDG keeps (`replacement_text_range`): a case where the range comparison accepts a token from another macro's text.
4. **Nothing else changed.** R10 refuses only lemmas (spec-only routines at file scope); a ghost STATEMENT written raw
   (`[[cerastes::ghost(int g = 1)]];` in a block) is still read as before; the proofs in report 3 (regeneration,
   rejections, walker listings: only the four re-expected files) say so: check one or two by hand.
Classify each finding blocking (a wrong verification, or a prefix route) / should-fix / note; mark each claim [R]
(seen in output you produced or code you read) or [I] (inferred); give each finding a program.
