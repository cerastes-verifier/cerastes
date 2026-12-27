# Carriers of two limits of the lint with leaves (record 0082 item 11), Part F1a's text, mutator-f1a

C = `S/mutator-f1a/carriers/` (`src/`, `vpr/` emitted with the no-prover hook, `plants/`, `out/`, `lintonly/`, `plant.py`,
`verdict.py`: `viper_mutate.py`'s Silicon command and map reading). All text c23; planted line = line of the `.vpr`.
No file of the tree was changed. 8 Silicon runs: A, B, C, D (first try), D, E, F, and one timing run of E's source.

| fault | file, planted line (change) | test | outcome before -> after | lint on the planted text |
|---|---|---|---|---|
| (3) tie slot by one element, with a leaf | `facts_wrong.vpr` L426: `_m0_pre(offset_of(p) + 1)` -> `+ 0` | existing `negative/forall_struct_facts_wrong.c`, `slot_second` | `division-by-zero @ L31` -> lost (L42, L49, L60 stay): **carrier** | takes it |
| (1) `__wf` row on the sibling leaf | `facts.vpr` L638-639: `keep_y__wf`, `_m1_post` -> `_m0_post` (ghost declared) | existing positive `forall_struct_facts.c` | verified -> `division-by-zero @ L50`: a positive turns red, **not a must-fail** | takes it |
| (1) the same, in the existing must-fail rows | `facts_wrong.vpr` L456-457 (`keep_x_only`, y -> x), L481-482 (`two_blocks`, x -> y), ghosts declared | existing `facts_wrong.c` | `L42`, `L49` both stay: **no existing must-fail carries (1)** (the sibling leaf is unknown there too) | (not linted: A also holds the slot plant; no claim) |
| (1) the same | `apart_p1.vpr` L210-211: the row's own quantifier `_m1_pre` -> `_m0_pre`, prior unchanged | **proposed** `apart_all` (scratch `src/apart_p1.c`): requires x > 0, then `100 / p[i].y >= 0` | `division-by-zero @ L34` -> lost (L22 stays): **carrier** | takes it |
| (2) binder-free `p[r].x` over `q` | `root_p2.vpr` L104, L140: the receiver over `p` -> over `q` | **proposed** `pick_other` (scratch `src/root_p2.c`) | `postcondition @ L28` -> verified: **carrier** | takes it |
| (2) binder-free `p->x` over `q` | `root_p2.vpr` L221, L256: `loc(member(p, 0), 0)` -> `q` | **proposed** `first_other` (the same file) | `postcondition @ L38` -> verified: **carrier** | takes it |

- The first D plant also moved the prior's quantifier (lint: "two trigger sets are the same") and is not counted; the row above is the second.
- Unplanted: C gave exactly `L22`, `L34`; E exactly `L28`, `L38`. A's and B's "before" are the tests' `expect:` lines (run2).
- Time: E took 138 s with one prover thread beside two other runs; `cerastes verify` of the same file 50 s at load 67.
- Lint: `scripts/lint_viper.py` sha256 4deadba89030b7ce, `CERASTES_JOBS=1`; B's copy has the added declarations on lines of their
  own with the map shifted (`lintonly/`).

## Landed (the orchestrator approved both); these rows supersede the three "proposed" rows above
Planted in the final files' own c23 Viper (`C/final/`), lint clean (only the scratch directory's missing-MANIFEST note).

| fault | file under `tests/memory/`, planted line (change) | test that turns red, its `expect:` | before -> after |
|---|---|---|---|
| (1) `__wf` row on the sibling leaf | L210-211, `apart_all__wf`, the row's own quantifier: `_m1_pre` -> `_m0_pre` | `negative/forall_struct_leaf_apart_shared.c` (`apart_all`), `division-by-zero @ L34` | L34 lost (L22 stays): **carrier** |
| (2) binder-free `p[r].x` over `q` | L163, L196: receiver over `p` -> over `q` | `negative/forall_struct_unindexed_wrong.c` (`pick_other`), `postcondition @ L42` | L42 lost: **carrier** |
| (2) binder-free `p->x` over `q` | L267, L299: the same | the same file (`first_other`), `postcondition @ L52` | L52 lost (L27 stays): **carrier** |
| (3) tie slot by one element | the row of (3) above | `negative/forall_struct_facts_wrong.c` (`slot_second`), `division-by-zero @ L31` | unchanged |

`pick_other` and `first_other` hold `q` as one cell (`reads(q->x)`), not as the range the scratch draft had: each alone took 59 s and
48 s with the range at load 70 to 73, 17 s and 20 s with the cell at load 76 to 77 (`cerastes verify`, c23).
Final times by `run_tests.py -j 1`, the file alone: `leaf_apart_shared` 9.9 s (c23) and 11.6 s (c++20) at load 56 to 61;
`unindexed_wrong` 27.3 s and 23.8 s at load 81 to 83 (61.4 s and 40.0 s with the range, at load 61 to 67). No new file: 27 stay.
