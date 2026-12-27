# Audit K, report 2: the fixes after Audit K (refs/tmp/e3-s1-k1 to refs/tmp/e3-s1-k2, frozen/k2)

**Verdict: PASS. Nothing blocking, nothing UNSOUND.** Both fixes do what they say, no C or C++ program I ran changes, and the diff adds no `inhale`, `assume` or axiom. **One should-fix (1): the new return in the lowering has no test.**

## Findings
1. **Should fix (coverage; the code itself FAILS CLOSED). No case pins `forall_expr`'s new return** (`src/vir/lower.cpp:16333-16347`). With that rule alone switched off the self-test still reports 5615 / 1795 / 0 problems. The getter case is an `rc`: `check_program` refuses it and the lowering never runs.
   *Closes it:* an `ru` twin of `fqk_rej_getter_result_at_a_quantified_parameter` (same program), expecting `the root of a quantified read's ghost function`. I ran the equivalent program (`getter_forall_result`) with the check skipped: k2 reports exactly this internal error; k1, and k2 without the rule, throw. The rejection floor in `scripts/check.sh` then becomes 1796.
2. **NOTE. The `Unmatched` case holds two backstops together, neither alone.** `fqk_guard_read_names_the_bound_variable_twice` passes with only `fq_collect`'s test out (`lower.cpp:16030`) and with only `contract_read`'s out (16944); it fails with both out, or with the matcher's answer changed (`vir.cpp:4661`). Each covers for the other, so no hole; a different text in each would let two cases tell them apart.
3. **NOTE. `quantified` is slightly wider than needed, on hand-built VIR only.** A getter whose clause passes `h` beside the array without reading through it (`forall(q, w, h)`), applied with the result at `h`: k1 lowered it, k2 refuses it. From C both refuse it with the same text (`p/g2_hw_rz.c`), because the encoder's set (`forall_parameters`, `encode.cpp:16185`) is built by the same rule. Fail closed; no change needed.
4. **NOTE. The branch "with nothing recorded, record it here" (`lower.cpp:16341`) was not reached by any case I built.** If an unrelated error is already recorded it adds none, which is safe: `errors_` is only appended to and is moved whole into the result (`lower.cpp:1032`).

## The three questions
1. **The new return.** (a) An error is always recorded where it returns: by reading (above), and in every case that reached it. (b) No program that lowered before can reach it: by reading, a class with no ghost gave an empty product of trigger sets, so `low::forall_` threw at that point in k1. Four bodies whose read a folding could drop (`false && a[i]`, `true || a[i]`, either arm of a conditional) file their ghost and lower the same in both. (c) No path to the "at least one trigger" exception is left in `forall_expr`: outside `f__wf` a class always has one set, and the rows come after the return. No THROWN in k2 over 59 hand-built cases, checked and with the check skipped; k1 throws in 11 of them with the check skipped (`requires_add` too, which report 1 did not have).
2. **`apply`'s refusal.** The set is right: a pointer in it is always in `named`, so the test is reached. The other arguments leave no such hole:
   - `*n` (`place_arg`) and the nested link (`link_arg`) are `Deref`s, refused by the "reads memory" test for a quantified parameter; a nested application also needs a getter whose only clause is its instance (by reading).
   - `cerastes_old_value` over the result is refused ("not a bare parameter"), quantified or not.
   - A getter whose own `requires` applies a `pure` function with a quantified clause: refused from C. Hand-built it lowers, the same in k1 and k2, with no ghost of a wrong root; its `__wf` holds an `==> false` row, so it should fail (read, not run in Silicon).
   - Still admitted, same Viper in k1 and k2: the result at a parameter that no clause names, with and without a clause over another parameter.
3. **The self-test cases, rule taken out:** getter result: fails (`result_ok` without the set). `*(a - i)`: fails, both with the matcher's `Sub` test out and with `check.cpp`'s `BadIndex` refusal out. `p[i][i]`: finding 2.

## Reproduced
| What | Result |
|---|---|
| The hand-built cases of report 1 (39 in its last driver) on k1 and k2 | one differs: `getter_forall_result`, THROWN, now REFUSED; Viper files identical |
| 20 new hand-built cases (`h4s.cpp`) | only the result at a quantified parameter differs |
| Every test and doc example that names a quantifier or a predicate (1941 files, 3431 runs, 2276 encoded), k1 against k2: log, Viper, map; no Silicon | identical, no internal error; one log differs in the path of the snapshot's `include/` only |
| 36 C probes (`p/`), c23 and c++20: getters at the result, at parameters, under `cerastes_old_value` | identical in k1 and k2 |
| Self-test k2 | 5615 / 1795 / 0 problems; its 11230 files equal to `S/k1/st` |
| `forall_unindexed_root_loop_wrong.c` with Silicon, c23 and c++20 | its one `expect:` line, L23; the edit adds `[[maybe_unused]]` and leaves that line alone |
| Checksums of `frozen/k2`; `format.sh --check`; `W/src`, `check.sh` and that test against the snapshot (01:16) | OK; 176 files conform; equal |

## Not looked at
The full regeneration (edg-backend's was running), `run_tests.py`, the lint, the other new tests with Silicon, `--strict-*`, and the three new cases on the base build. Equal Viper was taken as equal verdict.
Scratch: `S/auditor-k2/`, 2.1 GB (S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1`). Worth keeping: `h4s.cpp`, `one.sh`, `p/`, `mut/*.cpp`. The rest (binaries, objects, self-test output) can go: a safety check refused my one `rm -rf` of it, and I left it for you to delete. No process of mine is left.
