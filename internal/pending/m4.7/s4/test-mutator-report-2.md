# test-mutator report 2 (M4.7 session 4, step 2: question 742's times)

## Outcome
**No function-pointer shape is over 10 s without its integer twin matching** [R], but **the quiet measurement was not made**: the
machine never was quiet (S16's runs; one-minute load 16 to 36 from 01:57Z on). `quiet.sh` waited for no `java` and a load
below 4 and ran nothing. The table below is a second measurement UNDER LOAD, so the seconds are upper bounds and only the
pairing is evidence.

## The table [R] (`test-mutator/pairs/pairs.txt`, 02:14Z to 02:17Z; one of mine at a time, order swapped in round 2; 6 to 9 other java)
| program | Silicon s, r1 / r2 | integer control | s, r1 / r2 | load before (r1 / r2) |
|---|---|---|---|---|
| tab16 | 5.69 / 5.81 | ctl_int16 | 4.51 / 4.33 | 22 / 32 |
| tab16_local | **18.09 / 20.69** | ctl_int16_local | **21.27 / 21.05** | 23 / 33 |
| copy | 7.49 / 6.82 | ctl_copy | 6.16 / 5.45 | 29 / 33 |
| pred | 4.68 / 4.65 | ctl_pred (1 error, expected: no value clause) | 4.56 / 5.50 | 32 / 35 |
| list | 6.69 / 6.49 | ctl_list | 6.31 / 7.92 | 33 / 36 |

- `tab16_local` is the one shape over 10 s, and its integer twin is as slow or slower: record 0075's cost, not the function
  pointer's (as record 0076's "S62" says; 37 s on the old machine).
- The six programs question 742 names (`tab16`, `ctl_int16`, `tab16_local`, `ctl_int16_local`, `copy`, `ctl_copy`) are in the table.
- Nothing here is the real encoder: these are session 3's edited `.vpr`, C23.

## What differs from session 3's script
- `list.vpr` was not in the spike's archive: I emitted it again from `rec/c/list.c` with `frozen/base0` (ea9af945, no
  Silicon) and spliced it with `rec/tools/edit.py` (18 range facts and rows replaced) [R].
- **`ctl_list` is a reconstruction** [I]: no source or `.vpr` of it was kept. It is the same emission with the value clause and
  its `fold` rows on the integer cells, nothing renamed or stripped. It verifies, as session 3's did.
- Paths moved to `$S/test-mutator/quiet/` and `$S/test-mutator/pairs/`.

Addendum (02:4xZ): the waiting script was stopped before hand-back and never found a quiet moment (`quiet.txt` empty). The orchestrator has
closed question 742 on the table above.
