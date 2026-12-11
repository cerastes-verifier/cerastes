# Part M (M4.5f3, pulled into session 3): the map row for a measured instance at a recursive call (record 0074 item 20)

For every Part M agent; read with `build/m4.5f3/s3/briefings/common.md` and your role's section below.

**What it is.** Record 0074 item 20 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`; question 570; read
the item whole, with the owner's answer of today, question Q-s1-1): the `decreases` line of a method **and of a loop**
with an instance measure gains a second row for Silicon's permission failure on the measured instance: id
`predicateinstance.no.access`, reason `insufficient.permission` ("Accessing predicate instance might fail"), reported as
`termination` at the measure's C position (the function's first line when the measure is implied), text "at a
recursive call the list or tree this measure counts is open, or is not the one passed on, so the call cannot be shown
to descend". The `.vpr` text does not change (Flip F2: the map of every function or loop with an instance measure
gains one row; the lint's committed maps under `scripts/testdata/` are regenerated). Facts: P91 (c),
`internal/pending/m4.5f3/s1/reports/edg-backend-report-2.md` (search `predicateinstance`); the reproducer
`internal/pending/m4.5f5/s4/probes/P3_both_swapped.c` (exit 3 today: "Silicon reported an error that is not a known
kind"); `internal/notes/m4.5f.md`, "The unmapped Silicon error at an instance measure"; the registries,
`internal/pending/m4.5f3/planning/cold-read.md` note 8 (`silicon_output.cpp` `kErrorKinds`/`kReasons`; `run_tests.py`
`_VIPER_ERRORS`/`_VIPER_REASONS`; `lint_viper.py` `KIND_IDS`; `report.cpp` the rows a line accepts; no category
changes). `internal/pending/m4.5f3/planning/backend.md` §7, trap D1.

**Roles and files:**
- **edg-backend** (`src/driver`, `src/backend`): `silicon_output.cpp` (the id and reason known), `report.cpp` (a
  `decreases` line's second row accepts exactly that id and reason; positive identification: nothing else newly
  accepted anywhere).
- **il-analyst** (`src/vir`, `src/viper`): the second map row on the `decreases` line of a method and of a loop with an
  instance measure (and only those), at the measure's C position, with the text above; a self-test case per form.
- **lint-owner**: `KIND_IDS` (the `decreases` line kind admits the second id only where an instance measure stands)
  and the committed maps under `scripts/testdata/` regenerated (F2), the lint's tests.
- **test-mutator**: the harness's tables with their samples (`scripts/run_tests.py`, `scripts/test_run_tests.py`);
  `tests/annotations/negative/decreases_tree_swapped.c` from the reproducer (must-fail: `termination` at the call and
  the new row's `termination` at the measure, as the record says; pre-registered); a viper-smoke pin for the method form
  and one hand-made `.vpr` pin for the loop form (the owner's answer: no C program reaches it).

**Proof** (on a frozen build the orchestrator names): the regeneration against `build/m4.5f3/s3/g2/` (the base after
Part G): `.vpr` byte-identical, every `.map` difference exactly one added row on an instance-measure `decreases` line
(a script that checks this per file), nothing else; the VIR self-test; `rejections.py` unchanged; `test_run_tests.py`;
the lint's tests. Audit M (30 minutes) reads the diff.
