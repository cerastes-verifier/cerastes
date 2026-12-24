# test-mutator-b, report 2: Part S2's tests, the B1 additions and the self-test count patch (M4.7 s7)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. [R] = run or read this session, [I] = inferred.

## Outcome
- **S2 set: 42 files, one directory** (`S/test-mutator/S2/tests/`: 8 in `memory/`, 34 in `memory/negative/`; `S2/DELETE.txt` is empty). S2b is merged in. Includes the approved flip and the two re-pointed `twin:` lines. Headers ok (13093) [R]. Nothing is in `W/tests`.
- **On il-analyst-d's build (`s2c-dev`, `cerastes` sha256 `669ba287...`, copied to `S/test-mutator-b/s2bin/`): 41 of the 42 files, 78 of 78 runs, give the header's verdict, category and lines** (`S/test-mutator-b/s2-run/`, checked by `check_run.py`) [R]. The 42nd (`leaves_increment`, added after) was probed once, c23: refused [R]; not run in c++20 on that build. His sources were edited after that build (15:14Z).
- **On the frozen base:** every new rejected program verifies today, both modes (the one exception is the already-rejected `other_type_live`), and 24 of them are shown false natively with their `other.c` by gcc-16 and clang-21 (48 runs, `native_s2.log`; the uncalled pin has no `other.c`, the flip and re-pointed files are not mine to prove) [R]. Positives compile `-Wall -Wextra -Werror` as C23 and C++20 [R].
- **B1 additions (7 files, in `S/test-mutator/B1`): 22 passed, 0 failed on frozen `b1f`** (`b1-new-run.log`) [R]. B1 then had 65 files (16 + 49) and three `DELETE.txt` lines; 67 after report 3.
- **`S/counts-b1.patch`**: `VIR_CASES_MIN=5218`, `VIR_REJECTIONS_MIN=1607`; `git apply --check` ok against the tree [R].

## S2 files (names after `static_local_ext_`)
| files | what they pin |
|---|---|
| `block_result`, `_guard`, `_owning`, `_uninit`, `_vlibc` (c23 only), `_fn_type`, `_member`, `block_behind_reads` | 824: Table S2 rows 1 to 8 |
| `leaves_owning_no_output` (P1), `leaves_internal` (P2) | 828: case (1); a local only `main` reaches |
| `leaves_return_scalar`, `_struct`, `_element`; `_out_param`, `_conditional`, `_aggregate`, `_fnptr_arg`, `_strcpy_result` | 828: the ways out |
| `leaves_assign_value`, `_increment`, `_chain`, `_pointer_address`, `_mutual`, `_inline` (C only) | (b): what a keeping variable lets out |
| `leaves_uncalled_output` | pin of the over-refusal (M8): an uncalled declaration refuses too |
| positives `stays`, `owning_stays`, `block_borrowed`, `strcpy_statement`, `keeps_helpers`, `keeps_mutual`, `keeps_inline.cpp` | each with one `check` twin (`*_wrong`, `block_borrowed_content`) |
| `live_no_output` (flip), `live_hand_out`, `other_type_live` | approved under 831 (1) |

Changes to the drafts after their first runs (verifier limits, not the rule): no `pure` call and no `owning` pointer beside the array in `stays` (record 0064 item 7 refuses that pair); `keeps_helpers` uses a `while` with a measure; `block_result_vlibc` is c23; `leaves_mutual`'s measure.

## B1 additions (names after `pred_addr_`)
`getter_check.c` with `_stale`, `_wrong` (from `B1check/`, question 830); `getter_check_unfolded` and `_cell_kept` (`permission`, probes ca07, ca08); `getter_check_guard_false_alarm` (`lifetime`, cc03, the listed M8 limit); `loop_reject_goto_late_cell` (`unsupported_statement` at the `while`, u01: passes with il-analyst-c's fix). `DELETE.txt` gains `negative/pred_addr_reject_getter_check.c`.

## For you to decide or record
1. **S2 refuses a harmless program, by the record's case (2)** [R: `dbg2/static_fn.c`, verified on base, refused on `s2bin`]: `static int *where(void)` with `owns(*r)` returns `&s` of its own `static` local, only `main` calls it, and an unrelated declared `get` has an output. No other file can get the address. It is what "whether or not it carries the local's atom" plus "a return leaves" says; no test of the suite has the form. A user with a local getter would meet it: the owner's, or a line in the record and the page (M8).
2. **Two limits of today's verifier met while drafting**, both fail closed, for the handoff: (a) one function that calls a function lending an `owning` member, one lending an `owning` global, and `malloc` did not finish in 300 s on the base under load, while each part alone takes 13 to 22 s (`dbg/borrowed_in_one_function.c`); (b) a loop writing `p[i]` through `int *p = buf;` loses the value of an unrelated `static int` for a later `check`.
3. **Not covered by a test:** a dispatcher with a result block; a store in a global (same VIR node as the out-parameter); the comma's right side; vlibc's mark against a path (no such test can live in the suite). The `pure` point of the list is unreachable from code (il-analyst-d says the same).

Left: B2's final set. S2 adds no Viper row, so it has no mutation lane [I].
