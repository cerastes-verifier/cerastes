# edg-backend report 1 (S12 session 1, Step 0), 2026-12-23

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s12/build/s12/s1`, W = the worktree.

**Outcome: Step 0 is done.** Build, frozen base and baseline are in; V-1's list is the planning's 113; T-U's tools prove the script-made
moves of all 113 programs and 37 self-test cases. That is not a proof of the lowering: nothing has been compared with its output.

## Build and frozen base [R]
- Submodules with `--reference` to the main checkout's stores; EDG `f6ef17b29e`, Silicon `6b540aa45e`, silver `f02e701063`, vlibc `3e4d20f`.
- `scripts/bootstrap.sh` (`CERASTES_BUILD_JOBS=12`, under the build lock): rc 0, 117 s (`S/edg-backend/bootstrap.log`).
- `S/base-wt` detached at `8ad68eb3`; `side_build.sh` 55 s; frozen to `S/frozen/base/` (SHA256SUMS; README written 16:15:31Z).
- One sanity run through memrun: `own_list_limit_ordinary_loop_return.c --std=c23` gives `permission` at line 29, rc 1.

## Baseline (`S/base/`, `DONE`, `steps.txt`; runner `S/edg-backend/baseline.sh`; 16:15Z to 16:56Z) [R]
| Step | Result | Time |
|---|---|---|
| VIR self-test (`st/`) | 4890 lowering cases, 1418 rejection cases, 0 problems | 15 s |
| its lint (the files) | 4890 clean | 232 s |
| `regen_vpr.py -j 4` (`vpr/`) | 13086 expected, 13086 written, 0 missing | 670 s |
| corpus lint (`CERASTES_JOBS=1`) | 13086 clean | 1235 s |
| `rejections.py` (`rejections.txt`) | 5063 runs, 7221 lines | 150 s |
| `rejtexts.py` (`rej-out/`) | 5063 outputs, all exit 2 | 127 s |

**`selftest-lint rc=1` in `steps.txt`:** confirmed, a missing MANIFEST. My runner passed the directory `base/st`; the log said
`.vpr files but no MANIFEST: they cannot be tied to the current run (a stale or partial directory)` / `lint_viper: 1 problems in 4890 files`.
`check.sh` passes the files; the re-run by glob (`selftest-lint-files`, rc 0) is the result, and `selftest-lint.log` now holds it.

The corpus lint takes 21 minutes at one job (load 6 to 20). That matters for Commit L's and Commit 1's proofs: both lint commands over the
base and over the new text.

## V-1 [R]
- `S/v-list.txt`: **113** programs; `diff` with `internal/pending/s12/planning/spike2/list.txt` is empty. Depth 1: 105, depth 2: 8; one such return per method.
- `S/v-selftest.txt`: **37** self-test cases (the planning's count; it kept no list). All depth 1, one per method.

## T-U's tools (`S/tools/`)
- `v_list.py`, `move_ret.py` (forward), `unland.py`, `test_unland.py` (30 tests, OK) [R].
- Round trip, base against base-plus-moved [R]: programs 26173 files, 25947 identical, 113 proved; self-test 9780 files, 9706 identical, 37 proved;
  0 refused, 0 listed (`S/edg-backend/unland-roundtrip-{vpr,st}.log`). So each of the 150 landings has at most one C position.
- `S/moved/{vpr,st}/` with `README`: written; regenerated after the findings, byte-identical [R].
- **Your finding 1:** my `move_ret.py` did not move the call: in both modes of `own_list_loop_handover_then_return.c` `f_consume__1(v_m__1)` stays
  before the jump and the landing is empty; it compares file, line and column. 14 of the 113 landings are empty, the 14 `void` returns [R].
  The 4 `void` self-test cases: two empty; `olp_alias_freed` (3 lines) and `s16c_t_return_in_loop` (11 rows) move only rows at one position,
  distinct from the rows left before the jump [R: the base maps].
- **Finding 2:** `unland.py` refuses a landing with more than one C position, any non-row statement (`goto`, `while`, `label`, `inhale`, store,
  `res... :=`, call, a temporary assigned from a method of the file); it lists (no failure) the statements at the landing's position directly
  before the jump. Tests for both.
- **Finding 3:** already so: the new header must be in the generator's (line, category) order, is renumbered, re-sorted by the base numbers; a test
  in which the move reorders two expect lines.

**What `unland.py` does beyond the findings, or cannot do** (for the auditor):
- In a function with a result it *refuses* (not lists) anything between `res... :=` and the jump. Value rows come before the assignment, so this is
  stricter than a list; if the lowering writes a row there, it shows as a refusal.
- One position is not proof that it is the `return`'s: a landing made only of one earlier statement's rows (possible only for a `void` return that
  has no rows of its own) would pass. 7a's lowering builds a landing from what `ret()` writes after the value, so I see no path to it [I].
- An empty landing has no position, so nothing is listed for it.
- A call inside a `return`'s rows is refused; 7a names `out_<n>` among the locals rows assign, so if T-A's rows include a call, that shows as a
  refusal. None of the 150 moved landings holds one [R]; the landing line kinds are `assert`, `exhale`, `if`, `}`, `fold`, `exm_... :=`.

## Plan's T-U table
The first outcome row is what the real regeneration is checked against (V-1 inverts, everything else identical). No stop row applies so far.
The proof command per tree: `python3 S/tools/unland.py S/base/vpr <new vpr> --list S/v-list.txt` (and `st`, `v-selftest.txt`); `<new vpr>` is a
`regen_vpr.py --out` directory.

## The other tools (`S/tools/`)
- `memrun` (slice `cerastes-s12.slice`, 20 G; 12 G a run; 20 G a runner): tried [R]: `true` rc 0; 600 MB under `MEM_ONE=200M` killed, rc 137.
- `freeze.sh`, `side_build.sh`: used. `rejtextcmp.py`: tried base against base (5063, 0 differ).
- `snap_lane.sh <name> <frozen|-> [pathspec ...]`, `cut_lane.sh <ref> <msg file> <path=file | pathspec ...>`: shellcheck ok, **not run**.
- `box.sh`, `box_remote.sh`, `box_pair_times.py`: rewritten for `cerastes-s12` / `s12-check`; **not run**, the box not contacted.
- `lint_battery.py`, `mapcmp.py`: copied unchanged (`mapcmp.py` is S16's `merge_sort` compare, of no use here; `unland.py` compares the maps).

## State left
No process of mine running. A `lint_viper.py` from W's `scripts/` is running (not mine). The transient slice `cerastes-s12.slice` stays for the
others. Disk: `base` 714 M, `base-wt` 687 M, `frozen` 303 M. I edited nothing under `src`, `tests`, `scripts`, `doc`, `internal`.
