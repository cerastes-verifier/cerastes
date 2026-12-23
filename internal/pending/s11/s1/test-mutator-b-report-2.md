# test-mutator-b report 2 (S11 session 1): the 21 Part B files on `frozen/b1`

**Outcome.** **All 21 files meet their `expect:` lines in both modes on `frozen/b1`: 0 differences** [R]. The receiver pin is still
`permission`. `native-ok` passes for the 10 positives. `--check-headers`: 10994 of 10994 ok. No file was changed.

- One run per file, `S/tools/wrap_run_tests.py S/frozen/b1 <file> --jobs 1`, one after another, 01:19 to 01:35 UTC here:
  **122 passed, 0 failed, 0 skipped** (canaries, 42 verify runs, 40 native compiles), 993.6 s in all.
- Before the run: no other `run_tests.py` of this worktree (the `test_run_tests.py` in `ps` was M4.7's, in its worktree);
  `b1`'s binary and source checksums OK. After it: the same, the 21 files unchanged (sha256), no process of mine left.
- Logs `S/test-mutator-b/b1/<name>.log`, times `S/test-mutator-b/b1/times.tsv`. Load average 14 to 19 during the run.

**One thing to decide: `negative/heap_loop_null_root_two_nulls_dropped.c` took 279.5 s** for its two modes; the other 20 files took
16 to 47 s. The harness line does not split the modes, so the per-mode time is not known (not measured). The driver's limit is 300 s
per run [R: `tests/README.md`; the harness allows 600 s], so if one mode is most of the 279 s, a loaded full check could time it out.
[I] On `a1` it was the last file of the 30-run batch and its c++20 half was running at 22 s shortly before the batch ended, so it was
not this slow without 19b (there it fails earlier, and the states differ).
What I would do: 2 runs to time each mode (`cerastes verify`, c23 and c++20, on `b1`); if either is over about 100 s, shrink the
new file (drop the parameter root `p`, keeping the one null local: the pin is the back-edge leak row beside a null root) and
re-run it in both modes. I have not done either: the order was one run per file.

## The table (`tests/memory/`, prefix `heap_loop_null_root_`; seconds are both modes plus canaries)

| file | expect | b1, c23 and c++20 | s |
|---|---|---|---|
| `alias.c` | verified; native-ok | PASS | 35.6 |
| `array_member.c` | verified; native-ok | PASS | 46.1 |
| `assigned.c` | verified; native-ok | PASS | 42.6 |
| `loaded.c` | verified; native-ok | PASS | 43.0 |
| `local.c` | verified; native-ok | PASS | 47.0 |
| `param.c` | verified; native-ok | PASS | 35.8 |
| `two_nulls.c` | verified; native-ok | PASS | 46.1 |
| `negative/alias_both.c` | error permission @ L26 | PASS | 16.2 |
| `negative/array_member_past_end.c` | error out-of-bounds @ L26 | PASS | 35.5 |
| `negative/assigned_freed.c` | error permission @ L32 | PASS | 24.3 |
| `negative/loaded_wrong.c` | error check @ L30 | PASS | 38.6 |
| `negative/local_never_freed.c` | error leak @ L40 | PASS | 32.9 |
| `negative/local_wrong.c` | error check @ L37 | PASS | 41.4 |
| `negative/param_kept.c` | error permission @ L30 | PASS | 27.8 |
| `negative/two_nulls_dropped.c` | error leak @ L40 | PASS | 279.5 |
| `beside_part_local.c` | verified; native-ok | PASS | 41.9 |
| `beside_part_param.c` | verified; native-ok | PASS | 34.0 |
| `receiver_nonnull.c` | verified; native-ok | PASS | 24.7 |
| `negative/beside_part_local_wrong.c` | error check @ L36 | PASS | 39.2 |
| `negative/beside_part_param_wrong.c` | error check @ L29 | PASS | 29.2 |
| `negative/receiver_false_alarm.c` | error permission @ L35 | PASS | 32.2 |

## Audit B's two notes (added to `prereg.md`; no change to the tests)
- Part against part: no program observes the null test there, mine included (`array_member` fails on `a1` at the call only).
- The `continue` leak line (C L170, C++ L168 in probe `w1g`): none of the 21 files has a `continue`.

---

## Addendum: what costs the time in `two_nulls_dropped` (8 runs, 01:37 to 01:47 UTC)

**Outcome: the test's shape, not 19b. Not a stop by the plan's section 5.** Each run alone among mine, `cerastes verify` under
`timeout -k 5 300` in its own process group, no timeout fired, no process of mine left. Other agents' runs and load average 8 to 16
throughout. Files, logs and Viper in `S/test-mutator-b/slow/` (`times.tsv`, `one.sh`).

| run | program | binary | mode | s | errors |
|---|---|---|---|---|---|
| 1 | `two_nulls_dropped` | b1 | c23 | 74.6 | leak L40 |
| 2 | `two_nulls_dropped` | b1 | c++20 | 85.1 | leak L40 |
| 3 | `two_nulls_dropped` | a1 | c23 | 76.4 | permission L28, leak L40 |
| 4 | `two_nulls_dropped` | a1 | c++20 | 86.1 | permission L28, leak L40 |
| 5 | `two_nulls` (the correct sibling) | b1 | c++20 | 20.9 | verified |
| 6 | variant, both roots never null | a1 | c++20 | 56.1 | leak L40 |
| 7 | variant, both roots never null | b1 | c++20 | 79.9 | leak L40 |
| 8 | variant, without the parameter root `p` | b1 | c++20 | 23.8 | leak |

- Runs 1 to 4 [R]: the same time on `a1` and `b1`. On `a1` it does not end early: it reports the call and goes on to the back edge (it
  is one error more than `b1`, so not a strictly like-for-like pair).
- Runs 6 and 7, the comparable pair [R]: 79.9 against 56.1, ratio 1.42. The rule allows `1.5 x 56.1 + 10 = 94.2`, so accepted. It is
  one run each, and I had no run left to repeat it; if you want the 1.42 pinned, repeat 6 and 7 (twice each).
- The emitted text of `a1` and `b1` differs only in the `(v_X__n != null) ==>` antecedents [R: `diff`].

**My reading of the cause [I, from the Viper and the table].** The method has 58 `if`s, 30 of them empty (`if (a == b) { }` on the
three roots' receivers, blocks and liveness keys, and `if (k.. > none) { }` snapshot tests), each a point where Silicon can split the
path; they grow with the number of roots. The sibling has the same splits and verifies in 21 s. The dropped variant adds the `t`
branch in the body and a back-edge leak row (`forperm`) that FAILS, and a failing assertion is paid on every path that reaches it. So
the cost is about (number of paths) x (cost of one failed row): run 8, one root fewer, takes 24 s against 85 (about 3.6 times less).

**What I propose.** Keep the file unchanged. Per mode it is 75 to 85 s against the driver's 300 s, under the 100 s I named; my
worry above came from the 279.5 s total, which at load 14 to 19 means up to about 140 s a mode [I]. Removing `p` would give 24 s but
drop the case of two null roots beside the leak row. The splits per root are the loop encoding's own, on the base too: a line for
`internal/notes/m8.md` or M4.8's notes if a place count of three or four is expected to matter.

---

## Addendum: the three items for Commit 2 (01:47 to 01:52 UTC)

**Outcome: all done; every outcome as pre-registered** (`prereg.md`, "Commit 2's files") [R]. 4 new files (25 `heap_loop_null_root_*.c`
in all), both modes; `--check-headers` 10998 of 10998 ok; native compile ok.

| file (`tests/memory/`, prefix `heap_loop_null_root_`) | expect | b1 | a1 |
|---|---|---|---|
| `part_beside_part.c` | verified | verified | verified |
| `negative/..._part_beside_part_one_block.c` | check L28 | check L28 | check L28 |
| `receiver_declared_after.c` | verified | verified | not run |
| `negative/..._receiver_declared_after_wrong.c` | check L37 | check L37 | not run |

Harness totals: b1 20 passed, 0 failed (`c2-b1.log`); a1 0 failed (`c2-a1.log`).

1. **Part against part.** The positive is `w4.c`'s `c4a` and the twin its `w4a`, verbatim but for the name `f`. Both `Pins:` lines say
   the outcome is the same before and after 19b, the site is pinned by text and no program observes its null test. The emitted guards
   are `(v_s__0 != null) ==> (block_of(t__N) != ...)` [R].
2. **The workaround works.** `receiver_declared_after.c` verifies on `b1`. Against the false alarm, the declaration of `p` moved after
   the block of `x`, and the `free(p)` in the early return of `x == NULL` had to go (`p` is not declared there yet).
   **One file you did not ask for:** `negative/..._receiver_declared_after_wrong.c` (a false check of `*x` after the loop). A positive
   with no must-fail twin is a header error (`--check-headers`: "must be the `twin:` of a test under tests/memory/negative/"), so
   `check.sh` would have refused the positive alone.
3. **The comment** in `heap_array_loop_struct_member_ptr.c` line 4: corrected, one line changed, same line count (40). Its Viper and
   map on `b1` are identical before and after, both modes (no-Silicon hook, `diff -r`) [R]. The file was not run.

---

## Addendum: the token-held pair for Commit 1 (02:56 to 02:59 UTC)

**Both as pre-registered on `a1` and on `b1`, both modes** (12 passed, 0 failed each; logs `S/test-mutator-b/th-a1.log`, `th-b1.log`) [R]:
`tests/memory/heap_array_loop_cell_token_held.c` verifies; `negative/heap_array_loop_cell_token_held_about_zero.c` reports
`invariant-entry @ L21`. In the emitted c23 text of the twin (both binaries) the chain has the cell arm under `!tk_h2__0` and the range
arm under `tk_h2__0`, which is the one that is on [R]. The arm-removal mutant was not run by me: that it verifies is Audit LA-r's result.

One change against `range_bad.c`, made before any Silicon run: both files end with `free(r)` instead of `free(p)`. `r` was used by the
annotation alone, which draws front-end warning #550-D and fails `native-ok`. The loop text is the probe's.
`--check-headers`: 11000 of 11000 ok.
