## A. The session ledger

| Session | Date | Hours | `src/` lines | Audit reads | Questions | Closed |
|---|---|---|---|---|---|---|
| e1a | 11-11 | about 6.2 (inferred) | +1,943 −93 | 4 | 234–235 | full plan |
| e1b | 11-11/12 | about 7 before the box run | +2,754 −155 | 4 | 236–246 | full plan |
| e1c | 11-23/24 | 8 h 40 | +3,514 −294 | 4 | 247–263 | one cut (question 260) |
| e1d | 11-24/25 | 10 to 11.5 | +3,654 −195 | 5 | 264–289 | no cut |
| e1e1 | 11-25 | 7 h 40 | +4,944 −439 | 4 | 301–309 | no cut |
| e1e2, first | 11-25 | 9 h 50 | +2,387 −306 | 3 | 320–330 | split (Parts A, B of six) |
| continuation 1 | 11-26 | 8 h 50 | +3,142 −1,539 | 4 | 338–347 | split after C2 |
| continuation 2 | 11-26 | 7 h 10 | +2,051 −184 | 3 | 348–357 | split after D (2,051 lines against 800–1,500) |
| continuation 3 | 11-26/27 | about 21 | +5,141 −692 | 6 | 358–394 | closed inside Part E (more than 3 times its upper size) |
| continuation 4 | 12-01 | 10 h 02 | +1,271 −211; lint +687 | 6 | 395–406 | closed inside three dimensions |

Plannings: M4.5e1 (11-11), e1b, e1c, e1d, e1e, e1e2 (11-25), the continuation (11-26), what is left (12-01).
Totals for M4.5e1: about 97 hours of execution, `src/` about +30,800 −4,100, questions 224 to 419, 43 audit
reads, about 1,938 test files; the suite went from 13,428 to 18,557 passed. Over that period `lower.cpp`
grew from 18,728 to 30,601 lines, `encode.cpp` from 19,913 to 30,196, `lint_viper.py` from 3,443 to 11,756.
The full check on the box: 73 minutes at M4.5d2b2d, 74 minutes now (about 100 under the 24-job cap).

**Growth per session, net lines:**

| Session | `lower.cpp` | `encode.cpp` | `lint_viper.py` | `check.cpp` | `test_lint_viper.py` |
|---|---|---|---|---|---|
| e1a | +565 | +811 | +424 | +186 | +621 |
| e1b | +1,186 | +1,069 | +283 | +188 | +481 |
| e1c | +1,196 | +1,193 | +905 | +625 | +721 |
| e1d | +1,594 | +1,024 | +994 | +430 | +1,316 |
| e1e1 | +1,624 | +2,145 | +670 | +481 | +1,173 |
| e1e2 first (A, B) | +560 | +622 | +193 | +197 | +419 |
| continuation 1 (R, C1, C2) | +1,219 | +929 | +825 | +240 | +1,110 |
| continuation 2 (D) | +1,532 | +176 | +955 | +159 | +1,106 |
| continuation 3 (E, two dimensions) | +1,597 | +2,183 | +2,418 | +330 | +3,598 |
| continuation 4 (three dimensions) | +800 | +131 | +646 | +129 | +1,493 |

**Acceptance items today:** swap, the struct field update, array max, the exact sum and the aliasing traps
have tests (`tests/memory/verifast/swap.c`, `doc/…/tutorial/structures_point.c`, `arrays_max.c`,
`arrays_sum.c`, `tests/memory/negative/swap_vf_alias.c`). Missing: the linked list (M4.5f2);
`internal/differential.md` (it does not exist; M4.8); the mutation run (M4.8); an owner for the security
evaluation (S10 by this plan). No test asserts a message's text, so "self-framing diagnostics in source
terms" is checked by reading in M4.8. Fourteen C ports exist in `tests/memory/verifast/`.

