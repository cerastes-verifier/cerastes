# Part X, the second round (M4.7 session 2): the "handed out" rule. For every agent of it

Audit X ($S/auditor-report-3.md) found one wrong program that verifies (W1) and several correct ones the first form rejects. The rule is
rewritten: **record 0076 item 8, the bullets "Handed-out `static` locals", "A handed-out local is refused …" and "One
helper …"** (in the working tree; it wins over `part-x.md`'s X2 and over the comments in the code), with the reasons and
five conditions in `$S/advisor-report-4.md` Q1 (read it whole). In short:
- `s` is **handed out** when a function WITH a verified body can cover one of its output atoms (`owns`, `reads` or `live`, on the
  result or on a formal; whole object or scalar leaf) with `s`'s implicit atom, by `cov_of`'s own test: one helper, in the
  VIR, that `cov_of` itself calls.
- On a method WITHOUT a body only handed-out locals cover an output atom. The restriction sits inside `cov_of`, so that all its
  callers and `closure_cover` follow. The dispatcher keeps Commit 1's cover: **no line of a test committed in bd865404
  moves (a stop).**
- A handed-out local is refused where a method without a body carries its atom and (A) it brings a block, (B) it can hide a
  block of that method's contract, or (C) an output atom of that method has a pointee type that is `s`'s type or any
  sub-object's type (any depth, array elements included) and is reached through a load, or `cov_of` does not list every
  sub-object of that type.
- `init_state(&st)`: stays an error, with a message that names the `static` local, the call-back and the way out.
