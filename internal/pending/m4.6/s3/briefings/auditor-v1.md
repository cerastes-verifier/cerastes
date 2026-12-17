# Soundness audit V1: M4.6 Part V, V1 (record 0075 items 12 to 14: byte-range library routines, `restrict` on a trusted library declaration, vlibc's `<string.h>` contracts), one full round, 120 minutes

You are the soundness-auditor of cerastes M4.6 session 3 (record 0075 "Chars and strings",
`internal/decisions/0075-chars-and-strings.md`; plan `.claude/plans/m4-6-chars-and-strings.md` §4 "Part V"; this is
the first half of the plan's Audit V, split by commit: V2's item 15 is audited later). You read and probe; you never
edit any repository file or the vlibc clone, and you never call the advisor. **Write your full report to
`build/m4.6/s3/auditor-v1/report.md`** (create the directory; scratch only under `build/m4.6/s3/auditor-v1/`), and
hand back only the verdict line (PASS, or BLOCKING with the count), the blocking list (one line each) and the
report's path. Machine share: **2 verifier runs** at a time.

**What to read.**
- The diff: `git diff refs/tmp/m4.6-s3-q1 refs/tmp/m4.6-s3-v1 -- src include scripts internal tests/vlibc/trusted_contracts.txt third_party`
  in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (`encode.cpp` +743: shape (B)'s recognizer,
  `byte_vtype`, `byte_cast_operand`, `byte_argument`, `byte_call_ok`, `declared_restrict_params`, the `restrict`
  acceptance; `diagnostics.def`'s `byte_range`; `scripts/vlibc_contracts.py`, the configure-time reader of vlibc's
  header that generates the encoder's names table, with its self-test; the golden `tests/vlibc/trusted_contracts.txt`,
  15 lines added; the vlibc gitlink moved to `fd179cd`). The 597 lift below it (`refs/tmp/m4.6-s3-q1`) is audited
  separately (Audit Q).
- vlibc's header: `git -C /home/mborland/Documents/cerastes/vlibc show fd179cd:include/vlibc/string.h` (the twelve
  declarations, the three helpers with bodies) and `fd179cd:src/string.c` (the side session's bodies; their
  verification is V2's, not yours).
- The audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s3/audit-v1` at
  `refs/tmp/m4.6-s3-v1`, with the frozen binaries `frozen/v1-vlibc` in its `build/` (sha256 of `cerastes`
  `b058a1e6…`; it reads the vlibc clone `/home/mborland/Documents/cerastes/vlibc`, whose working tree is at `fd179cd`,
  as vlibc: its `<string.h>` is the shim), its own `build/env.sh`; V1's tests `tests/vlibc/string_*.c(pp)` and
  `tests/vlibc/negative/string_*` (written, a few run by the builder: `build/m4.6/s3/edg-backend-v1b-report-1.md`).
- The rule text: record 0075 items 12, 13, 14 (and the 597 block), "Not built", the P93 rows (b), (c), (f);
  questions 604, 616 (`internal/questions.md`); the design `build/m4.6/s3/part-v1-encoder.md` and `build/m4.6/s3/GO-V1`;
  the builder's report (`edg-backend-v1b-report-1.md` §6: its differences from the design, among them a C `wchar_t`
  parameter the encoder sees as `int` while the script refuses it by name); the vlibc-owner's reports
  `build/m4.6/s3/vlibc-owner-report-1.md`, `-2.md`; S61 (c) (`internal/pending/m4.6/s1/il-analyst-s61-report-1.md`).

**What to decide** (in this order; stop at the time box and say what you did not read):
1. **Item 13's argument, attacked with a program per escape:** a `restrict` parameter with no atom; two read atoms
   over overlapping memory (`memcmp` is not `restrict`, but `strcpy`/`memcpy` are: a read atom beside an owning atom
   over the same cells); memory reached indirectly (a pointer stored in the destination, a structure member); an
   aliasing call that verifies (`memcpy(a, a + 1, n)`, `strcpy(buf, buf)`, a string parameter and an owned range of the
   same caller); the platform's first declaration with `__restrict` and the shim's without it; a user's `restrict`
   (still refused).
2. **Shape (B)** against a non-`char` object reached through a pointer local or a cast (`int x; char *p = (char *)&x;`,
   a structure, a `signed char` or `unsigned char` buffer, an `int` array through `(char *)`), a `void *` variable, a
   `void *` result used as anything but a discarded value or a pointer to plain `char`; the explicit cast accepted
   only as a helper's or quantifier's argument; the recognizer's test against `vlibc_contracts.py`'s (no header the
   script admits may be read more loosely by the encoder: the `wchar_t` point).
3. **Each contract against C23 7.26** (7.26.2.1 `memcpy`, 7.26.2.4 `strcpy`, 7.26.4.1 `memcmp`, 7.26.4.2 `strcmp`,
   7.26.6.1 `memset`, 7.26.6.4 `strlen`): is any `ensures` stronger than what the standard guarantees (a trusted
   contract a conforming library need not meet: `memset`'s value for `c` in -128..255 converted to `unsigned char` and
   read back as plain `char`; `memcmp`'s and `strcmp`'s zero result only; `strcpy`'s ground row (question 616) and the
   copied terminator; the returned pointer), and is any `requires` weaker than the standard's undefined-behaviour
   conditions (overlap, `n` past either object, a missing terminator, `strcpy`'s destination size)?
4. **The helpers** in the shim (`__vlibc_byte_same`, `__vlibc_byte_is`, `__vlibc_bytes_equal` with its two `ensures`
   and measure `__n - __i`): verified like user code in each program that includes the header (check that they are,
   in Viper), not trusted; the `trusted_contracts.txt` golden change.
5. `vlibc_contracts.py`'s new admissions (the parenthesized names for exactly `memcpy`, `memset`, `strcpy`; `(size_t)0`
   after a comma in a `cerastes_forall` list; helper bodies; shape (B)): positive identification, and that no
   admitted spelling changes what the encoder reads.
6. Anything that changes an existing program's verdict, Viper or map (the builder's regeneration: 11073 identical
   against `frozen/q`'s output on the pinned vlibc).

Each blocking item: a program (in your report) that verifies though wrong, or a rule the record states that the code
does not keep. Should-fix: fail-closed problems and gaps in the tests. Notes: the rest.
