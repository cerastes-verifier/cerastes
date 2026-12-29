# test-mutator report 2: table T-P, item (4) on p0 (2026-12-29, 03:45Z to 04:20Z)

Table: S/t-p-time.md (all programs, both binaries, the repeats, the probes). Binaries: S/frozen/base/cerastes and S/frozen/p0/cerastes.
Every run through S/tools/memrun; at most 8 of mine at once. Nothing under tests/ or scripts/ touched. No counsel call.
Run: tp/ and g/ (base, p0, and the no-keep form on base, one after the other in one worker); C++ mode for shapes 1, 4a, 5, 14a
(R and both W). Added by me, not in the briefing: calls/ (4 programs and 2x2 repeats), combo/ (3 shapes, to draw the rule).

## STOP by the orchestrator's criterion
- g05_two_ranges_keep_after_field (verifies on base, 71 s and 84 to 92 s earlier): p0 gives NO VERDICT in 300 s. One run (a
  two-range program). Two read ranges of a struct, two int leaves, `return` in the loop. It is not answered with an error.
  The other ten G verify on p0 at the base's time.
## Not found
- No wrong program verifies on p0: every W is a `check` at its line or no verdict. 16a, 16b stay `permission` (as they should).
- Smoke probes: 66 of 66 reported (the 25 R that verify on p0, 4 of them C++).

## Times, against the same program without the keep (rule: 1.5 x + 10 s)
In: 01f, 01w, 02, 03, 04a (two int leaves; Wb 10.0 vs 3.9), 05, 06, 07a, 07b, 08a, 08b, 09, 11, 12, 13, 14a (R 15.5, limit 18.0),
14d, 14e, 15a, 15b; C++ 1, 4a, 5, 14a; G but g05.
Over:
| shape | field chunks (see below) | p0 | no keep |
|---|---|---|---|
| 04b one range, struct of THREE int leaves, nothing beside | 3 | Wa 152 to 229 s; Wb none ×3 | 4 to 6 s |
| 14b range + two read cells | 3 | none, all nine runs | 14 to 29 s |
| c1 range of two int leaves + one read cell | 3 | R 236, Wa 81, Wb 74 s | 6 to 8 s |
| c2 range of two int leaves + one owned range | 3 | Wa 27, Wb 50 s (minima of 3); R 17.0, in | 6 s |
| c3 range + one read cell + one owned cell | 3 | none, R and both W | 8 to 10 s |
| 14c two read ranges (one int each) | 2 | Wa, Wb none; R `permission` 140 s | 6 to 7 s |

## 14c R: the revised snapshot form is not enough for M > 1 (by reading the emitted text, not tested separately)
p0 lines 135 and 142 of run4/p0/14c_two_ranges_R.vpr: `kr := (least >= amt) ? amt : least / 2` for each of the two places.
Where p and q are one block and a slot was kept, `least >= amt` can hold for each place while the SUM of the two amounts is more
than the slot holds: the entry row fails. The first form, min(amt, least/M), is sum-safe; so is `(least >= M*amt) ? amt : least/M`,
which is the same thing. Fail closed (the base refuses the program too), and no regression can follow from it: where the base
verifies, every `least >= amt` and the sum fits.

## Recommendation: a rule of its own for loops
Call a "chunk" one leaf of one `requires` atom that holds the Viper field (range, cell or array part; read or owned).
Loops take today's text (kr = amt_k, no statement) where, for a field the loop's read range holds, (a) the `requires` has two or
more read ranges (or two read cells: `many_read_atoms`), or (b) the chunks are three or more.
This fits every measured program: all at two chunks or fewer are in (but two read ranges), all at three are over.
- `many_read_atoms` alone misses 04b, c1, c2, c3.
- `many_field_atoms` alone misses 04b (one atom), and gives up 14a, 14d and 14e, which are in the rule.
- Under (a)/(b), g05, 14b, 14c, 04b, c1, c2, c3 return to the base's text: g05 verifies again; the rest are today's `permission`
  and want pins. NOT measured: any prototype with this rule; matrices or rows beside another chunk; a heap part beside one.
Cost to say to the owner: a structure with two `int` members beside one `reads(*x)` cell keeps the false alarm in a loop.

## Session 1's CALLS have the same hole (the base binary, committed code)
calls/call_struct3_keep_Wa.c: one `reads_range` over a struct of three int members, two keeps, a lend, a false check after:
99.7, 102.1, 102.4 s; without the keeps 10.6, 7.4, 7.3 s. One atom, so neither 1917 nor 1919 covers it. R with keeps 13.2 s
(8.6 without). Two members at calls: 12.0 vs 8.5 s, in. Fail closed (time). NOT measured: calls or copies with two leaves and
one cell (three chunks). Item 3's rule wants the orchestrator's look.
