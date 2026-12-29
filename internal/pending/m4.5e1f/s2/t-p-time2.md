# T-P time, second table (test-mutator-2): shapes (a) to (g), 2026-12-29 04:22Z to 04:35Z

## (d), question 1922, first: a call (S/frozen/base), range over `struct Q {int x; int y;}` beside one `reads(*x)`, two keeps, lend, wrong check
| run | with the keeps | without |
|---|---|---|
| right program (R) | verified 89.9 s | verified 4.6 s |
| wrong check behind (Wa), run 1 (8 runs at once) | NO VERDICT, 300.2 s (exit 3) | check 10.6 s |
| wrong check behind (Wa), run 2 (about 4 at once) | check 268.3 s | not rerun |
So: a verdict within 300 s is not reliable (one run of two gave none).

## Loops (p0 with the keep; reference: the same program without the keep on the base), C mode, hard checks
R right, Wb wrong check in the body, Wa wrong check behind. Over the rule (1.5 x min + 10 s): twice more on each side, all runs listed.
Load: at most 8 runs of mine at once, other agents' runs beside (times vary: compare f1's three runs).

| shape (chunks) | run | p0 keep: answer, s (all runs) | no keep on base: s (all runs) | limit (1.5 x min + 10) | rule |
|---|---|---|---|---|---|
| local int array the loop writes (1) | R | ok 10.8 | 7.5 | 21.2 | in |
|  | Wb | check 13.6 | 7.9 | 21.9 | in |
|  | Wa | check 12.2 | 7.2 | 20.8 | in |
| one address-taken int local (1) | R | ok 8.3 | 4.7 | 17.1 | in |
|  | Wb | check 9.0 | 5.0 | 17.5 | in |
|  | Wa | check 8.6 | 4.7 | 17.1 | in |
| two address-taken int locals (1) | R | ok 7.9 | 5.8 | 18.7 | in |
|  | Wb | check 13.0 | 6.8 | 20.2 | in |
|  | Wa | check 8.7 | 5.7 | 18.6 | in |
| const global int table read (2: range + read-only block) | R | EXIT 3 internal check 5.0 | 4.8 | 17.2 | OVER |
|  | Wb | EXIT 3 internal check 5.6 | 6.3 | 19.4 | OVER |
|  | Wa | EXIT 3 internal check 5.7 | 5.6 | 18.4 | OVER |
| int from malloc (1) | R | ok 7.2 | 5.5 | 18.2 | in |
|  | Wb | check 8.1 | 5.2 | 17.8 | in |
|  | Wa | check 7.7 | 5.2 | 17.8 | in |
| rows + reads(*x) (2) | R | ok 25.0/24.8/24.6 | 7.5/8.0/8.0 | 21.2 | OVER |
|  | Wb | check 18.2 | 8.1 | 22.1 | in |
|  | Wa | check 19.8 | 7.6 | 21.4 | in |
| matrix + reads(*x) (2) | R | ok 24.4/24.1/24.2 | 8.2/8.9/9.0 | 22.3 | OVER |
|  | Wb | check 28.4/26.1/26.1 | 8.6/6.8/6.8 | 20.2 | OVER |
|  | Wa | check 23.2/23.1/22.9 | 8.4/9.4/9.5 | 22.6 | OVER |
| guarded range + reads(*x) (2) | R | ok 37.8/35.7/35.7 | 7.1/4.8/5.0 | 17.2 | OVER |
|  | Wb | check 29.9/27.2/26.6 | 6.9/6.3/6.3 | 19.4 | OVER |
|  | Wa | check 63.4/57.2/56.8 | 9.7/5.8/5.8 | 18.7 | OVER |
| offset range + reads(*x) (2) | R | ok 11.8 | 4.5 | 16.8 | in |
|  | Wb | check 15.9 | 6.5 | 19.8 | in |
|  | Wa | check 39.4/35.9/35.9 | 7.1/6.5/6.5 | 19.8 | OVER |
| string + char cell (2) | R | ok 12.3 | 5.9 | 18.9 | in |
|  | Wb | check 28.8/24.8/24.8 | 9.6/5.9/5.8 | 18.7 | OVER |
|  | Wa | check 20.6 | 7.4 | 21.1 | in |
| two array parts, lend in body (2) | R | ok 10.5 | 5.0 | 17.5 | in |
|  | Wb | check 18.7 | 9.0 | 23.5 | in |
|  | Wa | check 11.0 | 6.6 | 19.9 | in |
| heap array part + reads(*x) (2) | R | ok 10.4 | 7.3 | 20.9 | in |
|  | Wb | check 19.1 | 8.6 | 22.9 | in |
|  | Wa | check 13.9 | 9.1 | 23.6 | in |
| heap array part + read range (2) | R | ok 19.5 | 8.2 | 22.3 | in |
|  | Wb | check 25.6/20.0/19.8 | 5.8/10.9/10.7 | 18.7 | OVER |
|  | Wa | check 20.3/12.8/13.0 | 5.2/7.2/7.3 | 17.8 | in |
| two heap array parts (2) | R | ok 9.6 | 6.3 | 19.4 | in |
|  | Wb | check 9.4 | 5.1 | 17.6 | in |
|  | Wa | check 10.5 | 5.0 | 17.5 | in |
| range over {int a[3]; int n;} (2) | R | ok 9.9 | 4.8 | 17.2 | in |
|  | Wb | check 11.5 | 5.0 | 17.5 | in |
|  | Wa | check 11.4 | 4.8 | 17.2 | in |
| two-int struct, nested loops (2) | R | ok 17.3 | 6.3 | 19.4 | in |
|  | Wb | check 19.6/13.5/10.0 | 5.5/4.9/4.0 | 16.0 | in |
|  | Wa | check 18.7/12.9/13.1 | 5.8/4.9/4.8 | 17.2 | in |
| two-int struct, lend of the range in the body (2) | R | ok 13.1 | 4.0 | 16.0 | in |
|  | Wb | check 22.6/21.4/18.6 | 4.3/4.5/4.5 | 16.4 | OVER |
|  | Wa | check 15.4 | 3.9 | 15.8 | in |

## Reading
- (a) Locals beside (a local array, one or two address-taken ints, an int from malloc): all inside. Not chunks, nothing to add to the rule.
- (a4) A READ-ONLY BLOCK of the field (a `const` global `int` table; also a string literal beside a `char` range, x/lit_loop.c): p0 answers R, Wb, Wa
  all with exit 3, `internal check ... (cerastes bug: Loop invariant ... write / 2 might not hold on entry)`; the base answers the same program with
  `permission` on the range (a false alarm). Cause (read in run/p0/a4_const_table_R.vpr): the range may alias the block, so `least` counts the
  block's share, `kr` takes `amt_k`, and the block's own invariant `write / 2` then fails. The keeping call's amount subtracts the block's share
  (`perm(..) - (alias ? write/2 : none)`); the least statement does not. Fail closed (no wrong program verifies), but a "cerastes bug" text on a
  correct program. A call is not hit (x/tab_call.c: base and p0 alike). The rule as written counts a block as one chunk of three, so range + block
  (two chunks) takes the statement. Options: (i) no statement where the function holds a read-only block of the field (the base's text);
  (ii) the least subtracts the blocks' shares.
- (b), (c), (e), (f), (g): every two-chunk shape gives the right verdict (none late or missing); longest 63 s (under load).
  Over 1.5 x + 10 s (minima): rows + cell R (24.6 / 21.2); matrix + cell R, Wb, Wa (24.1, 26.1, 22.9 / 20 to 23); guarded + cell R, Wb, Wa
  (35.7, 26.6, 56.8 / 17 to 19); offset + cell Wa (35.9 / 19.8); string + char cell Wb (24.8 / 18.7); heap part + read range Wb (19.8 / 18.7);
  two-int struct with a lend in the body Wb (18.6 / 16.4).
  Inside: two array parts with a lend, heap part + cell, two heap parts, {int a[3]; int n;}, two-int struct in nested loops.
- So "two chunks or fewer are answered" holds; "two chunks or fewer meet the plan's §5" does not hold for a range beside a `reads` cell
  (rows, matrix, guarded, offset, string): 2 to 3 times over at the worst (guarded, 57 s against 5.8 s).

Programs: S/test-mutator-2/{gen2.py,t2,t2/nk,calls,x}; runs: S/test-mutator-2/run/ (p0, nk, re_*, dbase, dnk, re_d). S/test-mutator-2/mk3.py makes the table.
