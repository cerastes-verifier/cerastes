# S20 session 2, edg-backend report 2: the whole-tree proof of Commit 3 (c3 tests, frozen e1 binaries)

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2

## Outcome
No difference outside record 0085 item 6. No counsel call. The lane pass is NOT started.

## Checkout and binaries [R]
- `git diff refs/tmp/s20-s2-e1 refs/tmp/s20-s2-c3 -- src include`: empty.
- `S/c3-wt` = c3 (96c2b039b2), made with `mk.sh refs/tmp/s20-s2-c3 c3-wt e1`; e1-wt left as it was (clean, dc9bf78b95).
  `sha256sum -c S/frozen/e1/SHA256SUMS` in `S/c3-wt/build`: all three OK (cerastes eab92361.., fe c2c9fb30..,
  selftest 2ce1ddaf..).
- Two traps of a checkout that is not the binary's own, both met and redone:
  1. 25 regeneration runs missing: all `vlibc_source_fixture` tests (the binary reads that directory only in e1-wt).
     Regenerated from e1-wt (`tests/vlibc` byte-identical) and copied into `S/c3/vpr`. `S/c3/steps.txt` keeps
     `regen rc=1` for this.
  2. First refusal pass: 171 header mismatches (`annotation_macro_changed` at c3-wt/include/cerastes.h, and the 32
     fixture runs). Fixed: `c3-wt/build/env.sh` CERASTES_INCLUDE_DIR -> `e1-wt/include` (identical), fixtures run from
     e1-wt. Redone: `S/c3/steps-again.txt` (rejtexts, fixtures, rejections all rc=0, ALL). The first outputs are kept
     as `rej-out.first`, `rejections.first.txt`.

## Comparison with S/base [R] (`edg-backend/cmp_proof.py S/base S/c3 S/c3/cmp`; log `S/c3/cmp/trees.log`)
- (a) `.vpr` with `.map`: 20,007 raw byte-identical; 4 files differ and are given back exactly (text and map) by
  undoing 4 `li_` lines each:
  - tests/memory/forall_struct_loop_fill.c (c23, c++20); its source changed in one header comment line only
  - tests/memory/negative/loop_keep_held_global_range_wrong.c (c23, c++20); the range form
  Both store a leaf of a named array of structures at a growing index not started at the literal 0.
  MANIFEST and .regen.lock are not programs; MANIFEST differs by the added and removed tests only.
- "unkeep.py gives them back": only its rule-D part can. The whole tool also removes rules A to C's value rows, which
  THIS base already holds (checked: it undoes 4 and 1 such rows there, and the text then differs). `cmp_proof.py`
  calls `unkeep.ghosts`, `move_expects`, `restore_map`. I changed `tools/unkeep.py` `ghosts()` to take the range
  form `k < offset_of(base) + li` (it refused it); `--test` ok.
- (b) self-test files: 6,226 byte-identical, 19 new `loop_below_*.vpr`, none gone, one changed:
  `e1e2b_loop_keep_false_alarm.vpr` (the approved flip): equal to the base's but for its `//` header lines and
  4 `li_` lines; its map is equal after undoing them.
- (c) refusals: 7,516 runs in both, raw texts differ 0 (`cmptexts.py`), record tags and lines changed 0
  (`cmprefusals.py`), c3's header mismatches 0 (11,141 lines, as the base).
- (d) the only base program gone: tests/memory/negative/array_struct_loop_keep_false_alarm.c. New: 19 tests
  (1 doc example, 7 `memory/loop_below_*`, 11 `memory/negative/loop_below_*`).

## The lane pass
- `S/orch/changed.lst`: 21 files under `S/c3-wt` (the 2 changed programs, the 19 new tests; the doc example is under
  doc/, not tests/). `run_tests.py --check-headers` over them here: 21 of 21 ok.
- Shipped: c3-wt (13:47Z, env.sh again 14:01Z), the list, `tools/rt2.py` (now takes RT_ROOT) and
  `tools/rt2-changed.sh`; e1 and e1-wt were there. On clang4: all 21 files and the tool paths exist, e1 sha256 OK.
  Nothing was run there (rsync and file tests only).
- Start (4 jobs by day):
  `ssh -i ~/.ssh/id_rsa matt@clang4.cpp.al "docker exec -d cerastes-s20 bash /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2/tools/rt2-changed.sh 4"`
- Read (the last line is `rc=N`):
  `ssh -i ~/.ssh/id_rsa matt@clang4.cpp.al "tail -40 /home/matt/cerastes-lanes/s20/w/build/s20/s2/lane/rt2-c3.log"`

## internal/encoding.md (the coordinator's third item)
Four lines added after the "Loops (item 10)" bullet's last sentence (item 6 as built). Read first: the emitted text of
`loop_below_range` and `loop_below_nest` (c23) and `lower.cpp` `loop_element_index`, `loop_starts_at_zero`,
`loop_below_invariants`. Not committed.
