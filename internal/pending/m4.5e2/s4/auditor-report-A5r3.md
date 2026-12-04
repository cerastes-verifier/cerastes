# Audit A5r3 (M4.5e2 session 4): scoped re-read of the Viper lint after the lexical gate (snapshot f8fb1d7c, parent a62e9a36)
(Saved by the orchestrator; probes copied to build/m4.5e2/s4/audit-A5r3/ (d/, p/, esc/, head/).)
VERDICT: NOT CLEAN. Two blocking routes remain; both pass the committed lint a62e9a36 and the frozen snapshot alike, and
both are independent of the freeze. Every A5r2 repro is now refused by both.
1. BLOCKING: a digit glued to `inhale`/`assume` hides the keyword: INHALE_WORD_RE = \b(inhale|assume)\b (:386, :12463);
   Python sees no word boundary between a digit and a letter; Silicon's integer literal has no look-ahead
   (FastParser.scala:458) and a keyword needs only !identContinues after it (:61). Repros (d/): `var zz: Int := 0inhale
   false` after line 154; `0assume false`; row 156 `assert ((v_x__2 == 4) ? 1 : 0) != 0inhale false` and `0assume`: both
   lints clean, exit 0; Silicon verifies the `assert false` twin; controls fail / are refused. Same mechanism for every
   \b keyword pattern (CHECK_WORD_RE :397, WHILE_WORD_RE :399, item 15 (f)); Silicon accepts `requires a >= 0decreases _`.
   Corpus: 0 of 12,299 files have a digit directly followed by such a keyword. Fix: refuse a number token directly
   followed by an identifier-start character, `(?<![A-Za-z0-9_$])[0-9]+[A-Za-z_$]`, on non-comment text; tests d1-d4.
2. BLOCKING: a top-level `define` is admitted (in TOP_KEYWORDS :428, refused by no rule; only `import` is, :12488), and
   a macro may take the name of a domain function: `define offset_of(p) (0)` appended: both lints clean; Silicon verifies
   (every offset_of(...) becomes 0); `domain D { function dn(x: Int): Bool }` + `define dn(x) (true)` + `assert dn(a)`
   verifies (control fails); a macro over a top-level function is a Silicon error. Not determined: a corpus must-fail
   file turned verifying by one define line; a define inside a method body. Corpus: 0 files have a define. Fix: refuse
   the token `define` anywhere in code; tests.
3. Should fix: Python's Unicode \w \b \s \d vs Silicon's ASCII lexer; by reading, non-ASCII, \f, \v, ' outside a comment
   are Silicon parse errors (reasoned); refusing anything outside printable ASCII and tab on non-comment lines removes
   the dependence.
4. Note: the lexical gate does what item 15 (h) says (no string, annotation or block comment can open; import paths
   refused; mid-line bodyless methods refused). Not examined: an axiom mid-line inside domain Block (AXIOM_DECL_RE :384
   anchored at line start).
5. Note: on B3-B5 the snapshot prints the "forall outside the shapes" finding as a warning (the committed lint as a
   refusal); the files are still refused (exit 1) through the item 15 (h) findings.
Ran: A5r2's nine repros refused by both lints; 13 Silicon runs; freeze sweep on 9 files: 500 mutants, 302 caught, all
still refused after the freeze.
