# Audit A5r2 (M4.5e2 session 4): last scoped re-read of the freeze after the string rule, snapshot 04aa4165 (refs/tmp/e2-s4-frz3)
(Saved by the orchestrator; probes copied to build/m4.5e2/s4/audit-A5r2/ (esc/, a5r/).)
VERDICT: NOT CLEAN. Two blocking routes to an unchecked assumption, both also through the COMMITTED lint fac40df5.
1. BLOCKING: a block comment that spans lines defeats the (h) rule (lint_viper.py:12469-12474, BLOCK_COMMENT_RE :394,
   comment :390-392): the rule tests each raw line with no block-comment state; a line that begins inside a block comment
   and starts with `//` is skipped although the comment closes on it; `/*/` and `*/*` pair differently. Repros after
   line 154 of array_literal_decay.c.c23.vpr, Silicon with `assert false` next: E1 `/*` then `// */ @a("x //") inhale
   false`; E2 `/*` then `/*/ @a("x //") inhale false // */`; E3 `var zz: Int := 2 /*` then `*/* @a("x //") 3 inhale false
   // */`; E4 `/*` then `// */ @a("x` then `// ") inhale false`: frozen lint "1 files clean", exit 0, Silicon verifies.
   [A, B] twins at line 56 (B3-B6): clean or warning only, exit 0, Silicon verifies. The committed lint fac40df5 is
   clean on E1-E4 and B6 too. 0 of 8,098 .vpr files contain `/*`. Fix: the rule on src.code and/or refuse any block
   comment; must-fail tests E1-E4, B6.
2. BLOCKING (older, no string needed): a lone `\r` hides an `inhale`: lint_file reads with path.read_text() (:13017),
   which turns a lone CR into \n; Silicon's line comment ends only at \n (FastParser.scala:40). Repro e5_cr.vpr: `// foo\r/*`,
   `inhale false`, `// */`: the lint blanks the inhale as a block comment; Silicon reads it as code: frozen and committed
   lint "1 files clean", exit 0; Silicon verifies `assert false` after it (control fails). Fix: read without newline
   translation; refuse any `\r` (0 of 8,098 files have one). Not determined: lint_directory's read path.
3. Note: a `"` after a complete `/* */` is refused; tab-prefixed `//` and `/* c */ // ...` agree with Silicon; unicode
   quotes refused through `@` (Silicon's quote is ASCII only, read); FF/VT/U+00A0 are parse errors for Silicon (reasoned).
Check (1): A5r's repros all refused (exit 1). Check (3): sweep on 41 files, 4,136 mutants, 2,339 caught, all still
refused after the freeze.
