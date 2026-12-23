# lint-owner-d (M4.7 session 2, Part X): the lent amount beside a held `static` local

You replace lint-owner-c (its context is full). Read first: `$S/briefings/common.md`, record 0076 item 8 (in the tree),
`$S/lint-owner-c-report-1.md` and `-2.md`, the end of `$S/interface-notes.md` (il-analyst-d's emitted text), `$S/il-analyst-d-report-2.md`
item 1. Role `lint-owner-d`: report `$S/lint-owner-d-report-<k>.md`, state `$S/lint-owner-d-state.md`, scratch
`$S/lint-owner-d/`. Your files: `scripts/lint_viper.py`, `scripts/lint_mutate.py`, their tests, `scripts/testdata/`. **1 lint JVM.**
**The task:** at a call, the amount lent for an atom the callee keeps (no `ensures` partner) may now be
`(perm(lv(p)) - S) / 3` in the place of `perm(lv(p)) / 3`, S a sum of `(lvloc(block_of(p)) == lvloc(GB_s) ? amt_s : none)` over the
caller's own held `static` locals that the callee carries too. The lint refuses it (16 problems in the self-test's
`fnptr_decl_consumed_*.vpr`). Accept exactly that shape, positively: each term a `static` local whose implicit atom the caller
holds with that `amt_`, each once, only for a consumed atom at a call of a method that carries that local; the row beside it as
the lint wants it today. Nothing is assumed by an amount (Silicon checks every row), so this is a shape rule: keep it narrow all
the same. Unit tests clean and refused (a wrong `amt_`, a local the caller does not hold, a term twice, a kept atom, a call
of a method that does not carry the local). Whether the callee may have a body is being decided now: write the rule by what
the callee carries, not by its body.
Proofs: the touched classes, then `test_lint_viper.py` whole once, `test_lint_mutate.py`, `test_viper_tokens.py`; the lint over the current
self-test's `fnptr_*` output. Report 1. Commit 2 waits for it.
