# test-mutator-d report 2: Part N1's tests, pre-registered (86 files)

**Outcome.** 86 files under `$S/part-n-tests/`, with `INDEX.md` (file, expect, twin, pins, the ten hazards, the unsure
predictions, what is not pinned). Every verdict is a prediction from record 0076 items 13 to 16; none comes from a run.
- `tests/memory{,/negative}/` (first commit): 15 positives, the twins (`error`), 21 `rejected` pins of N6 and the order rule.
- `two/tests/memory{,/negative}/` (8 files, not for the first commit): `two_append`, `two_push_all` and six twins.
  `negative/pred_place_reject_second_instance.c` is a pin of the first commit that the two-instance commit flips.
The count is over the briefing's "about 60": one twin per hazard and per shape of row.

**Checked** [R]:
- `--check-headers` on a throwaway overlay (`$W/tests` plus all 86): 7508 of 7508 headers ok.
- gcc and clang `-Wall -Wextra -Werror`, C23 and C++20: the 17 positives are clean; every twin compiles (`-w`).
- On frozen `q1` (no N1): all 86 are refused, exit 2, before Silicon. This showed three front-end warnings in twins and
  pins (two `#177`, one `#550`), removed; the three changed files were re-run.
  It does not check the predictions: `q1` stops at the first place form of each function.

**Decisions you may need**
- Does `cerastes_owns(n[0])` license `nodes(*n)`? The record does not say; I wrote no pin.
- Twins that change a contract drop `main` (else the caller fails too and the file has two errors).

**Predicted mutation survivor** [I]: the separation row at a return (no C program makes `*n` point into the block of
`n` inside the callee). The call-side row has `keep_self_cell`.

**Not run.** No Silicon run of the new programs, no timing, no `viper_mutate.py`, no `run_tests.py` test run.
`byref.c` was read from `/home/matt/old-computer-backup-20261222/home/Documents/verifast/tutorial_solutions/byref.c`
(the briefing's `~/Documents/verifast/...` does not exist on this machine).
The port differs from it: locals load `*n` (the direct `&(*n)->next` is refused by N4 and pinned), the contracts add
`nodes_count` (the node clause's `INT_MAX` bound needs it), and `stack` has a `stack_count` getter.
