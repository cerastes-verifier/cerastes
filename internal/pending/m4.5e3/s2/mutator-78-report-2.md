# mutator-78 report 2 (2026-12-27): the two seed series again, after the watchdog's kills

## Result
`n == 4` is still supported against the old text, but it does not remove the tail: **2 of 448 seeds do not finish in 60 s**
(seeds 301 and 421; 52 and 58 s of CPU). The old text: 9 of 224. The header said "1 of 448 (6.7 s)"; that run was a killed one.

| series (C++20 claim query in the whole log) | seeds | not finished in 60 s | wall > 3 s | CPU > 3 s | median / max finished | load |
|---|---|---|---|---|---|---|
| old text, `4 <= n` | 0..223 | 9 | 60 | 25 | 2.6 / 55.0 s | 13..66 |
| of those, 24..223 (the "12 of 200") | 200 | 8 | 58 | 23 | 2.6 / 55.0 s | 26..66 |
| of those, 0..23 | 24 | 1 (seed 23) | 2 | 2 | 2.1 / 3.5 s | 13..37 |
| new text, `n == 4` | 0..447 | 2 | 6 | 3 | 2.0 / 3.8 s | 13..66 |

- Load: S15's session ran beside us (1-minute load 13 to 66 on 32 threads), so wall times are about double the first series';
  "did not end in 60 s" is 20 to 30 times the median and every such run had 52 to 60 s of CPU, so load does not explain them.
- Every finished run: exit 0, no `(error`, all 4 claim queries answered `unknown`. No seed answered `unsat` (the claim never proved).
  The unfinished ones answered 1 to 3 of the 4, so they are stuck in a claim query.
- Seed replay is not clang4: there the old text lost 4 of 7 runs of the day and 1 of 5 of mine, far more than 9 of 224. What shows
  the repair on clang4 is the 15 of 15 (and 4 of 5 for the old file). **Those runs were not touched** (nothing of the watchdog runs
  there). The same holds for the local Silicon runs (z3's parent is java): p1 to p3, the atoms times, the test runs.
- The log replayed for `n == 4` is the program of the committed file (its Viper is identical to the variant's).

## What changed in the tools
`mutator-78/seeds.py` (the first one kept as `seeds-first.py`): per seed, status `ok | EXIT<n> | KILLED-SIG<n> | TIMEOUT`, the
answers to the claim queries, the count of z3 errors, wall, CPU and load. `z3 -memory:4000`. Run by `a/rerun/one.sh` under
`xargs -P 3`, one `memrun` scope a seed; a lost scope writes `RUN-LOST` (none did). Lines: `a/rerun/orig.txt`, `a/rerun/n4.txt`.
No watchdog kill was added during the rerun (88 before and after).

## Which old numbers the kills touched (`mutator-78/match.py`: kill time and age against each old file)
81 of the 88 kills are of my series' parents; 7 more are of my other local z3 runs or unidentified.
- Old text, seeds 0..23 (printed only): 2 kills; "23: 6.1 s" was a kill (it does not finish in 60 s now).
- Old text, `seeds-orig.txt` (24..223): 16 kills. Recorded times that were kills with 2 s or more of life: seeds 33, 44, 92, 93,
  130, 175, 190, 205, 212, 215. So "12 of 200, up to 20 s" counted 8 or 9 killed runs as finished, and no run could ever
  exceed the watchdog's 20 s: "no timeout at 30 s" was an artefact.
- `n == 4`: `n4.seeds` 7 kills, `n4-more.seeds` 10, among them seed 301 ("6.7 s", killed at 6 s) and seed 421 (killed at 1 s):
  the two that do not finish now.
- Variants: `plain` 13, `non` 7, `nle` 7, `m3` 14, `nnon` 7 kills. Their counts in report 1 are not reliable and were NOT rerun,
  so whether another variant has no unfinished seed is not known (about 10 minutes each if you want it).
- "Memory past 8 GB" in report 1 and my state file was wrong: both `smt.qi.profile` runs that printed `Killed` were watchdog
  kills (12:51:49Z and 12:52:09Z, parent `timeout`).

## Texts
- Header line 6: now "did not end within 60 s in 9 of 224 runs" and "in 2 of 448 runs (fewer, not none)". One line changed, 22
  lines, `expect:` at L16; `--check-headers` 14915 of 14915. Not committed.
- **The commit message of fceea164a0, in main, still says "12 of 200 runs before (up to 20 s) and in 1 of 448 after (6.7 s)".**
  I cannot amend it. For the follow-up commit: "The seed counts in fceea164a0's message are wrong (a watchdog killed runs that
  were counted as finished): rerun, the old text did not end within 60 s in 9 of 224 seeds and the new one in 2 of 448."
