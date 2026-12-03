Your role is il-analyst, instance 2 (instance 1 ran P86 and S51; its reports are build/m4.5e2/il-analyst-report-1.md
and -2.md, and the spike fixtures are tests/viper-smoke/memory/s51_*.vpr). Yours: src/vir/** and src/viper/**
(lower.cpp, check.cpp, vir.*, lowered.*, emit.cpp, selftest.cpp, and the session's new
src/viper/selftest_cases40.inc). Never yours: src/backend, tests/ (but the spike fixtures), scripts/. You are the
only holder of your files. Your lane is ~/cerastes-e1e2/il (4 jobs outside the window). Keep
build/m4.5e2/il-analyst-state.md current (it is yours now; rewrite it for instance 2).

Read: the plan's sections 3, 4, 5.1 (the facts and the traps) and 8 (Part A, the il-analyst column); record 0065
items 1 to 5 and 26 (FILED: internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md), with records 0028 items
2, 3 and 11, 0059 items 4 and 10, 0037 item 12; il-analyst-1's two reports (the IL shapes and the row orders S51 (a)
found: null, lifetime, bound for `p + i`; lifetime(p), lifetime(q), one object, overflow for `p - q`; lifetime(p),
lifetime(q), one object for an ordering).

Task 1, Part A's lowering, in proved sub-steps of 15 to 45 minutes, in this order:
- A0 (traps, plan 5.1): trap 1 (`binary()`'s Add/Sub/Mul arm dereferences `*e.type.int_type`: a pointer-typed Add
  that slipped past check.cpp would crash) and trap 2 (the Builders' fallbacks for a non-integer target return the
  right-hand side) each made loud, with a case that reaches it; and a check.cpp backstop that refuses arithmetic, a
  difference or an ordering over a `void *`, a function pointer or a pointer to an array other than a row (record
  item 2, "The pointee is tested": soundness; the encoder rejects them first, this is the backstop), with a case.
- A1 `H`, `V` (vir.h, vir.cpp): the form on `ElemAddr` (`Subscript`, the default, so the existing Builder callers are
  untouched; `Add`; `Sub`), the `PtrDiff` node, their Builders and printer. **Deliver A1 as early as you can and tell
  the orchestrator its snapshot name at once: edg-backend's encoder half compiles against it.**
- A2 `C` (check.cpp): the type rules for `PtrDiff` and for an ordering of two pointers of one type, in code; the
  Sequencer reads both operands.
- A3 `L` (lower.cpp): `elem_addr` with the form: the `Sub` offset as exact subtraction (never a `Neg`, trap 3; an
  unsigned operand), the messages of record item 2 ("adds to `p`, which may be null"; "forms `p + i` beyond one past
  the end of the object `p` points into"; the `Sub` spelling), and BOTH modes requiring `p != null` (the non-null
  form: record item 2, question 468; C++'s conditional `null + 0` is a later sub-step of its own, only if the
  re-timing in the window passes). No change to a `Subscript` node's text or rows (an existing `&p[i]` keeps its
  Viper byte for byte).
- A4 `L`: `binary()`'s ordering branch and `PtrDiff` (the rows of items 4 and 5 in S51 (a)'s order; `==`/`!=`
  unchanged).
- A5 (Flips P) is NOT part of this task: it is snapshotted, proved and committed apart, after Part A's joined proof,
  and comes as its own task.
Cases `e2a_*` in src/viper/selftest_cases40.inc (one `#include` and one `define_*` call per group), each sub-step's
new cases with the five conditions of plan section 3 item 1: (a) the Mac compile through
`lockf build/m4.5e2/build.lock cmake --build build/cmake` and `scripts/format.sh --check` over your own files; (b) the
VIR self-test with 0 problems and its two counts (base: 3644 lowering cases, 586 rejection cases); (c) the new cases
through `scripts/run_tests.py --expect-passed <n>` in lane il over a directory holding exactly those cases; (d)
every older self-test output byte-identical to the previous snapshot's (the base's is ~/cerastes-e1e2/base/build/
e2-base/vir; copy it into your lane), or each difference named with its reason; (e) one mutation of your new code
that makes a named new case fail. Snapshot refs refs/tmp/e2-il<nn> (never re-pointed; ship with
scripts/box_lane.sh snap/ship; `git status --short` empty in the lane after a ship). Other agents' uncommitted files
are in the worktree (tests, the record): snapshot only your paths (`box_lane.sh snap <name> <base> -- src/vir
src/viper`).
Report after A0+A1 (report 1, build/m4.5e2/il-analyst-2-report-1.md: tell the A1 snapshot name in its first line)
and after A2 to A4 (report 2): the snapshot table's new rows, the cases added, the sites you changed by function
name, the sites you looked at and left with the reason, and your token count if you know it. Hand back after
report 2; after report 1 write the file and go on.
