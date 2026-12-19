# go-l1 (M4.6 session 7, orchestrator): question 657's fix, code phase

Build `design-l1.md` **Fix B and B-V together** (the owner prefers the wider fix where the narrow one leaves a hole a
user would meet: `reads(*p)` on a `char` beside a literal is one). Record 0075 item 9 now has the paragraph "Amended in
session 7 (question 657 ...)": read it; it wins over the design.
1. **Scope, by positive identification:** the subtraction applies exactly when the loop carries the held group rows
   (move the "loop carries the groups" decision, `lower.cpp` about 29019, before the snapshots) **and** the place is a
   parameter's or the entry's `argv` place (liveness: B), or a parameter's cell place over the field of a carried
   group's cells (value and flag: B-V). Local, heap and global places: unchanged (the narrow predicate of the design:
   no passing program's Viper changes). One subtracted term per carried group, in `held_group_rows` order.
2. **Proofs before you freeze** (pre-registered; anything else is a STOP): the VIR self-test (directory argument, never
   `--help`) 0 problems, `diff -r` against `$S/m3/st/` (Part M's final self-test outputs, written by edg-backend-base):
   only the new `selftest_cases72.inc` cases' files new, nothing else differs; `regen_vpr.py --cerastes <your build>`
   over every test into `$S/il-analyst-l1/vpr/`, `vprdiff.py` against `$S/m3/vpr/`: every program byte-identical
   (Viper and map); the reproducers and `r1`, `r2` verify (Silicon); the consuming-callee twin and the design's other
   twins fail at their rows; `scripts/format.sh --check`.
3. **Freeze** into `$S/frozen/l1/` (three binaries, `SHA256`, README last with the `src/` hash `find src -type f | sort
   | xargs sha256sum | sha256sum`), then report 2 (the emitted text of the new snapshot rows for the lint, the C tests
   you propose with their expected rows) and hand back. Machine share 2.
