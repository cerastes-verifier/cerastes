# Part B: pre-registration (test-mutator-b, S11 session 1)

Written 2026-12-21 23:51 UTC, before any verifier run of these files. Every test runs in c23 and c++20. "base" = `S/frozen/a1`
(Part A, no 19b). "after" = Part B's binary. Lines are of the file named. Files under `tests/memory/`.

| file | expect (predicted after 19b) | what it exercises | predicted on a1 (base) | UNSURE |
|---|---|---|---|---|
| `heap_loop_null_root_param.c` | verified; native-ok | token place of a parameter beside an earlier parameter that may be null (`add_token`) | permission @ L22 | none |
| `negative/heap_loop_null_root_param_kept.c` | permission @ L30 | the callee keeps the block: back-edge row at the loop body's closing brace | permission @ L25 (the call); nothing at L30 | a second error at L30 |
| `heap_loop_null_root_local.c` | verified; native-ok | token place of a pointer local beside a parameter that may be null; a field of the parameter's block carried by the invariant | permission @ L31 | the user invariant `o->n == 7` (not in spike 4) |
| `negative/heap_loop_null_root_local_wrong.c` | check @ L37 | the carried field is 7, the check says 8 | permission @ L31, check @ L37 | whether the base reports the check too |
| `negative/heap_loop_null_root_local_never_freed.c` | leak @ L40 | `free(q)` after the loop dropped | permission @ L31, leak @ L40 | whether the base reports the leak too |
| `heap_loop_null_root_two_nulls.c` | verified; native-ok | a local block beside a null local and a parameter that may be null | permission @ L28 | none |
| `negative/heap_loop_null_root_two_nulls_dropped.c` | leak @ L40 | a block allocated in each iteration and dropped: the back-edge leak row beside null roots (19b widens its token exemption) | permission @ L28, leak @ L40 | whether the base reports the leak too |
| `heap_loop_null_root_array_member.c` | verified; native-ok | `char` array member of both structures: the pairwise guard of two heap array places (and the token) | permission @ L22, perhaps @ L26 | whether the store L26 is reported too; the c++20 form of `'x'` changes nothing |
| `negative/heap_loop_null_root_array_member_past_end.c` | out-of-bounds @ L26 | precondition one wider (`n <= 9`, 8 elements) | out-of-bounds @ L26, permission @ L22 (perhaps @ L26) | whether out-of-bounds stands alone at L26 after 19b (the store's permission row must not be a second error) |
| `heap_loop_null_root_assigned.c` | verified; native-ok | a root null at entry, assigned in the loop to the borrowed block (`hb_o` in the guard) | permission @ L27 | accesses through `o` inside the body (its places are off) |
| `negative/heap_loop_null_root_assigned_freed.c` | permission @ L32 | the body frees the block through `o` | permission @ L27, perhaps @ L30 | the category at L32 (`permission`, not `lifetime`); one error only |
| `heap_loop_null_root_alias.c` | verified; native-ok | two roots one block (`x = a`) beside a null root: exactly one token place | permission @ L23 | none |
| `negative/heap_loop_null_root_alias_both.c` | permission @ L26 | two roots one block, both non-null, no null root: the callee needs the token twice | permission @ L26 (the same: unchanged by 19b) | none |
| `heap_loop_null_root_loaded.c` | verified; native-ok | roots read through a pointer (`h->x` may be null, `h->y` borrowed) | permission @ L24 | whether the contract form through `h` verifies for another reason (not in spike 4) |
| `negative/heap_loop_null_root_loaded_wrong.c` | check @ L30 | `h->x == NULL` is not provable | permission @ L24, check @ L30 | whether the base reports the check too |

Checked before any verifier run (no Silicon): `run_tests.py --check-headers` 10988 of 10988 ok; all 15 compile with
clang-21 and gcc-16, both modes, `-Wall -Wextra -Werror` (`__CERASTES__` undefined); the frozen `a1` accepts all 30
(file, mode) pairs with no diagnostic (`--cerastes_verify_selftest=silicon_timeout`); the c23 Viper of every file has
at least one `block_of(..) != block_of(..)` between two roots and none has a null antecedent (`vpr-a1f/`).
`oracle/*.new.vpr`: the same Viper with spike 4's hand edit (`edit.py`), not yet run.

## The fourth site of T-B and the receiver false alarm, written 2026-12-21 23:59 UTC, before any run of these files

From `il-analyst-b-report-1.md` (the probes in `il-analyst-b/p28/`) and record 0065 item 19b at `cd75cad7`. Both modes.

| file | expect | what it exercises | predicted on a1 (base) | UNSURE |
|---|---|---|---|---|
| `heap_loop_null_root_beside_part_param.c` | verified; native-ok | value place of a parameter's cell against the array part of a parameter that may be null (p28/a) | permission @ L22 (the write of `*x`) | none |
| `negative/heap_loop_null_root_beside_part_param_wrong.c` | check @ L29 | `*x = 0` before the loop, the check says it still is 0 | permission @ L23 only (the check holds there: the loop keeps `*x`) | whether the base reports the check too |
| `heap_loop_null_root_beside_part_local.c` | verified; native-ok | the same with a local block and a local structure pointer (p28/b) | permission @ L30 | none |
| `negative/heap_loop_null_root_beside_part_local_wrong.c` | check @ L36 | the check says `*x` still is 0 | permission @ L30 only | whether the base reports the check too |
| `heap_loop_null_root_receiver_nonnull.c` | verified; native-ok | control: the structure pointer is not null (p28/e_control, its unused parameter `c` removed for `native-ok`) | verified | none |
| `negative/heap_loop_null_root_receiver_false_alarm.c` | permission @ L35 | FALSE ALARM, stays after 19b: receiver disjointness against a null root's member (p28/e_recv_two_locals) | permission @ L35 (the same) | none |

Checked before any verifier run (no Silicon): `--check-headers` 10994 of 10994 ok; native compile (clang-21, gcc-16, both modes) ok;
`a1` accepts the 12 (file, mode) pairs with no diagnostic; the c23 Viper of the four `beside_part` files has
`block_of(x) != block_of(t__N)` with no null antecedent, that of the receiver pair `x != loc(member(p, k), 0)`
(`vpr-a1h/`).

## After the runs on a1 (before-a1.log, before2-a1.log; 23:52 to 00:02 UTC). No `expect:` line was changed.

All 42 (file, mode) pairs; base = `frozen/a1`. As predicted, both modes, except:
- `assigned_freed`: permission @ L27 and permission @ L32 (predicted L27 and perhaps L30);
- `beside_part_param_wrong`: permission @ L23 and check @ L29; `beside_part_local_wrong`: permission @ L30 and check @ L36 (predicted
  the permission alone: I expected the base to keep `*x` across the loop, and it reports the check too);
- `array_member`: permission @ L22 alone (L26 was UNSURE). Its `Pins:` comment was corrected after the run (one comment line): the
  pairwise part guard is not what fails there.

## After the run on b1 (`b1/times.tsv`, 01:19 to 01:35 UTC): all 21 files meet their `expect:` lines in both modes. No line changed.

Two notes from Audit B for this table (no action in the tests):
- the part-against-part site has no program that observes its null test (pinned by text only);
- a leak at a `continue` is reported at another line in C than in C++ (probe `w1g`); none of these 21 files has a `continue`.

## Commit 2's files, written 2026-12-22 01:49 UTC, before any run of them (both modes)

| file | expect | b1 | a1 | UNSURE |
|---|---|---|---|---|
| `heap_loop_null_root_part_beside_part.c` | verified; native-ok | verified | verified (the site is pinned by text) | none |
| `negative/heap_loop_null_root_part_beside_part_one_block.c` | check @ L28 | check @ L28 | check @ L28 | none |
| `heap_loop_null_root_receiver_declared_after.c` | verified; native-ok | verified | not run | whether the order of declaration is enough (if not, it is not a workaround and nothing is pinned) |
| `negative/heap_loop_null_root_receiver_declared_after_wrong.c` | check (the CHECK line) | check | not run | none |

## Commit 1's pair from Audit LA-r, written 2026-12-22 02:56 UTC, before any run of these files (both modes)

| file | expect | a1 | b1 | UNSURE |
|---|---|---|---|---|
| `heap_array_loop_cell_token_held.c` | verified; native-ok | verified | verified | none |
| `negative/heap_array_loop_cell_token_held_about_zero.c` | invariant-entry (the clause's line) | invariant-entry | invariant-entry | none |

Correction before the first run (no Silicon run had happened): both files free the block as `free(r)` where the probe had
`free(p)`: `r` was used by the annotation alone, which draws front-end warning #550-D and fails `native-ok`. Loop text unchanged.

## Four files reshaped by lint-owner-c (coordinator's decision, two older lint limits: internal/pending/s11/s1/lint-limits/), written 2026-12-22 03:41 UTC, before any run of the new texts

The contract of `f` stands in two `CERASTES_REQUIRES` clauses instead of one conjunction; nothing else but a sentence on the Pins: line. Every line
after it moves by one. The files were uncommitted: a replacement. Predictions are those of the old texts, moved by one line.

| file | expect (old -> new) | b1 | a1 |
|---|---|---|---|
| `heap_loop_null_root_array_member.c` | verified; native-ok (unchanged) | verified | permission @ L23 |
| `negative/heap_loop_null_root_array_member_past_end.c` | out-of-bounds @ L26 -> **L27** | out-of-bounds @ L27 | permission @ L23 and out-of-bounds @ L27 |
| `heap_loop_null_root_beside_part_param.c` | verified; native-ok (unchanged) | verified | permission @ L23 |
| `negative/heap_loop_null_root_beside_part_param_wrong.c` | check @ L29 -> **L30** | check @ L30 | permission @ L24 and check @ L30 |
