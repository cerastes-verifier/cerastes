# Part M (M4.5f3 session 4): the map row for a measured instance at a recursive call (record 0074 item 20)

For every Part M agent; read with `build/m4.5f3/s4/briefings/common.md` and your role's section below.

**What it is.** Record 0074 item 20 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`; question 570; read
the item whole, with the owner's answer Q-s1-1): the `decreases` line of a method **and of a loop** with an instance
measure gains a second row for Silicon's permission failure on the measured instance: id `predicateinstance.no.access`,
reason `insufficient.permission` ("Accessing predicate instance might fail"), reported as `termination` at the
measure's C position (the function's first line when the measure is implied), text "at a recursive call the list or tree
this measure counts is open, or is not the one passed on, so the call cannot be shown to descend". The `.vpr` text does
not change (Flip F2: the map of every function or loop with an instance measure gains one row; the lint's committed
maps under `scripts/testdata/` are regenerated). A lemma whose measure is an instance gets the row too (it is a method).
Facts: P91 (c), `internal/pending/m4.5f3/s1/reports/edg-backend-report-2.md` (lines 35 to 50: the id from Silver's
`PredicateInstanceErrors.scala:14-19`, the reason the driver already knows, the position: the method's `decreases`
line); the reproducer `internal/pending/m4.5f5/s4/probes/P3_both_swapped.c` (exit 3 today: "Silicon reported an error
that is not a known kind"); `internal/notes/m4.5f.md`, "The unmapped Silicon error at an instance measure"; the
registries, `internal/pending/m4.5f3/planning/cold-read.md` note 8 (`silicon_output.cpp` `kErrorKinds`/`kReasons`;
`run_tests.py` `_VIPER_ERRORS`/`_VIPER_REASONS`; `lint_viper.py` `KIND_IDS`; `report.cpp` the rows a line accepts; no
category changes); `internal/pending/m4.5f3/planning/backend.md` §5 ("The unmapped error at an instance measure") and §7,
trap D1. **Positive identification:** nothing newly accepted anywhere but that id with that reason on exactly those
lines.

**Order (Part L is under audit, Commit 6 not cut):** the driver (`src/driver`), the harness and the test pins may be
written now; **`src/vir/lower.cpp` is not edited until the orchestrator says Commit 6 is cut** (an audit fix to Part L
may land there); **nobody builds in `build/cmake` until the orchestrator says** (the Part L tests run on `build/`'s
binaries); compile-check with `-o /dev/null` (`build/m4.5f3/s4/gcc15/cmds.txt`, clang++-21 and g++-15).

**Roles and files:**
- **edg-backend** (`src/driver`, `src/backend`): `silicon_output.cpp` (the error text "Accessing predicate instance
  might fail" known as the id `predicateinstance.no.access`), `report.cpp` (a row accepts exactly that id and reason
  only when the row says so: the second row of a `decreases` line). Nothing else newly accepted.
- **il-analyst** (`src/vir`, `src/viper`; after Commit 6): the second map row on the `decreases` line of a method and of
  a loop with an instance measure (and only those), at the measure's C position, with the text above; a self-test case
  per form (method, loop, lemma).
- **lint-owner** (after its Part L rules): `KIND_IDS` (the `decreases` line kind admits the second id only where an
  instance measure stands) and the committed maps under `scripts/testdata/` regenerated (F2); the lint's tests.
- **test-mutator**: the harness's tables with their samples (`scripts/run_tests.py` `_VIPER_ERRORS`/`_VIPER_REASONS`,
  `scripts/test_run_tests.py`); `tests/annotations/negative/decreases_tree_swapped.c` from the reproducer (must-fail:
  `termination` at the call and the new row's `termination` at the measure, as the record says; pre-registered); a
  viper-smoke pin for the method form and one hand-made `.vpr` pin for the loop form (the owner's answer: no C program
  reaches it), in `tests/viper-smoke/`.

**Proof** (on a frozen build the orchestrator names): the regeneration against `build/m4.5f3/s4/l1-orch/vpr` (Part L's,
the base for Part M): `.vpr` byte-identical, every `.map` difference exactly one added row on an instance-measure
`decreases` line (a script that checks this per file), nothing else; the VIR self-test against
`build/m4.5f3/s4/l1-orch/selftest` (only the new cases); `rejections.py` unchanged; `test_run_tests.py`; the lint's tests.
Audit M (30 minutes) reads the diff.
