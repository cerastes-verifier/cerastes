# lint-owner-L7: item 7 lint and unlive.py done; r4 NOT linted (no S/r4, no S/frozen/r4)

Rule `lint_atom_read_rows`: the row is a `permission` assert at a loop's entry and end of body, alike at both (entry: before a kept walk's `w_h_` too). Both message tails, by kind (suffix: owns/reads/live/ranges; plain: `*_block`; no atom text: either). r1-r3 text for `owns` rows is now a finding.

| check | result |
|---|---|
| sweep, 61 row files given the suffix by hand (not r4 emissions) | 1218 mutants, 0 survivors; lint clean |
| same, old text | 40 `ar-kind` "survivors": the mutant adds the missing words |
| F5 `cg-` sweep, 145 files | 4319, 0 survivors |
| r3 self-test files | 6252 clean |
| F5 corpus files + R1/auditor-P by r2 (147) | 64 findings |
| ablation of the new conditions | each fails a test; the `_carried_read` fix was not ablated |
| test_lint_viper / test_lint_mutate, selected classes | 205 / 48 OK |
| unlive.py `--test`; r1/vpr against b1/vpr | 81 cases OK; 19959 identical, 6 restored (the 12 files), 0 failed |

Not run: whole suites, run_selftests.py, r2/vpr whole with the final lint (old lint: no finding in it), any verifier.

## Open
1. The 64 findings (goal 1 not met there): 6 auditor-P array-member programs (`abp_N__0` chain, "retaken", `forall`). Base emits the same forms for an `&v`-taken owner with an array member (probe lint-owner-L7/probes2/p2_nosite.c, 12 findings); it refuses the six themselves. No corpus test has the shape.
2. Question 2314 rule: none. 4 of 7 base twins assign no bare default (the read is inlined `cells ? read : 0`); bare `null` also occurs in right files; encoder and user sites look alike.
3. Rows dropped or weakened at BOTH places pass the lint; the twins carry that.
4. Widened an old rule: the `forperm` exemption accepts a by-name term stated `offset_of(P) == 0` by the invariant (family "stated"; base emits it too).
5. Fixed two false positives in L5's F5 rules (`_lint_carried_site`, `_carried_read`).
6. Outside S21's column: `_lint_vpr_once`, `forperm_exemption_problem`, `lint_heap_token`; new `_invariants_at`, `stated_offset_zero`.
7. `git add -N` done on scripts/testdata/atom_reads/.

## Join: unlive.py
Use W/internal/pending/s21/tools/unlive.py; S/tools/unlive.py lacks item 7.
`python3 -I <it> <new>/vpr <base>/vpr --list <new>/restored.txt`, and the same for `st`.
It only takes rows out: an atom r4 moved behind its owner's rows would still differ and be reported failed.

Counsel calls: none.
