# test-mutator-a2, report 5 (S16 s1, lane A): step 2 on `frozen/a1`

**Outcome: all 26 new tests match the prereg in both modes (52 of 52 runs, one each); native-ok 44 of 44 on the 10
positives; the five V-A programs are within the time rule. One number is over plan section 4: the parked
three-real-cell program takes 121 s at its best of three (c23, verified). It is not in the test set.** [R]

All runs one at a time, one `flock lane-a.slot` each (Audit A queued on the same slot). Runner `test-mutator-a2/run.py`
(evaluation is `run_tests.evaluate_verify` with lane A's `build/env.sh`, which points at `frozen/a1`; not an invocation
of `run_tests.py` itself). Logs `test-mutator-a2/runs/`. Other sessions were live: 1-minute load 27 to 5.

## 1. New tests [R]
`test-mutator-a2/once.tsv`: 52 `ok`, 0 off. So every `expect:` line, category and line number, stands as registered;
no header was changed. Positives verified; negatives report their one error at their one line.

## 2. Multi-call times, seconds (load) per run; the first is the suite pass, then two more for the mixed pair [R]
| test | c23 | c++20 |
|---|---|---|
| owning_cover_mixed_nobody (two calls, no body) | **61**@20, 39@11, 37@9 | **64**@20, 43@10, 36@9 |
| owning_cover_mixed_body (two calls) | **68**@27, 45@11, 32@8 | 58@21, 40@10, 39@8 |
| owning_param_nobody_calls (2 real cells, 3 null) | 31@19 | 34@19 |
| negative/.._calls_leak (3 null) | 35@15 | 27@14 |

Minima are all under 60 s (the rule's "run twice more, compare minima"). At load 20 and more the mixed pair goes over
60 s: a margin of about 1.5x on a quiet machine, to know for a slow CI runner. [I]

## 3. V-A, base then a1 per program and mode (`va.tsv`), limit 1.5 x base + 10 s [R]
| program | c23 base / a1 | c++20 base / a1 |
|---|---|---|
| negative/owning_field_cover_caller_free | 22.9 / 21.2 | 20.4 / 20.1 |
| negative/owning_field_cover_fresh_leak | 21.5 / 20.0 | 21.2 / 16.4 |
| negative/owning_field_static_return_free | 8.3 / 8.1 | 7.0 / 6.9 |
| owning_field_cover | 25.2 / 25.3 | 23.5 / 26.9 |
| owning_field_static_return | 7.7 / 8.7 | 7.8 / 7.5 |

Each row of `va.tsv` reads `ok` for the rule and for both sides' expectations.

## 4. Parked three real cells (question 789), `frozen/a1`, c23 [R]
147.5 s (load 7.5), 144.6 s (7.0), 120.7 s (5.5); all `verified`. **Minimum 120.7 s.** Over plan section 4's 60 s for a
three-call program ("still over: stop and ask"). For comparison, earlier and not same-load: 101 s by il-analyst-a's hand
edit (load 3), 40 s for three uncovered calls (report 2). Not run: the base (it has no clause there, so no like figure),
c++20.
**Decision for you:** what I would do is keep it out of the suite and record the figure as a known cost (the registered
multi-call tests pass under 60 s), and not take answer 781's refusal for it.

## Not run
Lint; the mutation lane (step 3, after Commit 1); c++20 of the three-cell program.
