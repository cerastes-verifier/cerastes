# edg-backend-check, report 3 (03:36Z, 12-28; all on 67c4f6525e)

## static will not end by 05:30Z unless it runs elsewhere (estimate, inferred)
static here is serial at 1 job.  At 03:35Z: 508 of about 680 self-test units, none failed; it is waiting in test_lint_mutate
(25 of about 59 units; FqClassTests alone took 672 s).  After the self-tests comes the token table (regen_vpr at 1 job:
about 0.22 s x about 18,500 runs, about 70 min), then walker oracle, run-time contracts, docs.  End: about 05:40 to 05:55Z.
clang4 is idle since 03:25Z.  What I would do: run `static` there too, at 32 jobs (about 25 to 35 min, my guess), with
`box.sh part static 32`; the scripts are ready and it has not been started.  The first green static counts; I then stop the
other one (my own unit or container processes).

## Ended green (exit 0; no FAIL; nothing lost to the time limit; every skip is "runs on macos only")
| part | machine, jobs | start | end | passed / failed / skipped | VIR | last line |
|---|---|---|---|---|---|---|
| long | clang4 base, 24 | 01:56:58 | 02:41:23 | 156 / 0 / 0 | - | part long green (not the full check) |
| tests-1-of-7 | workstation, 12 | 01:18:03 | 02:28:13 | 6372 / 0 / 0 | 811 | part tests-1-of-7 green (not the full check) |
| tests-2-of-7 | workstation, 16 | 02:29:21 | 03:34:25 | 6516 / 0 / 1 | 885 | part tests-2-of-7 green (not the full check) |
| tests-4-of-7 | clang4 b2, 32 | 03:01:56 | 03:24:47 | 5856 / 0 / 3 | 818 | part tests-4-of-7 green (not the full check) |
| tests-5-of-7 | clang4 base, 28 | 02:46:22 | 03:15:21 | 6495 / 0 / 2 | 861 | part tests-5-of-7 green (not the full check) |
| tests-6-of-7 | clang4 b2, 32 | 02:35:05 | 02:58:14 | 6580 / 0 / 3 | 823 | part tests-6-of-7 green (not the full check) |
| tests-7-of-7 | clang4 b2, 32 | 02:03:23 | 02:30:18 | 6238 / 0 / 0 | 899 | part tests-7-of-7 green (not the full check) |

VIR cases of the six ended tests parts: 5097; the floor is 5938, so tests-3 must bring 841.

## Running
- tests-3-of-7: workstation, 16 jobs, started 03:35Z (end about 04:35Z, by tests-2's 65 min).
- static: workstation, 1 job, started 01:18:04Z.
Counsel calls: none.  No waiter of mine is running.
