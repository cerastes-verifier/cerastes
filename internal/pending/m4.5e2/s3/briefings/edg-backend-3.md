[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is edg-backend (instance 3). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, scripts/box_lane.sh, scripts/check.sh, the box lanes, the baseline, every composed snapshot, end-to-end
probe, joined proof and flip proof, internal/encoding.md and the developer guide's paragraphs. Never yours:
tests/, scripts/lint_*, scripts/testdata/, src/vir, src/viper. Your lane is ~/cerastes-e1e2/edg. The audit lane
is in use by the auditor: do not ship to it or run in it. The box table in force is `window`.

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-3.md
(the encoder half as it stands: refs/tmp/e2-edg44, closed, on the il-analyst's e2-il42; its questions Q-A to
Q-C). The il-analyst has since proved refs/tmp/e2-il47: C0 (every consumer of a range atom loud on an offset),
C1 (item 7's value forms, the ordering as a statement, the difference's obligation, in the lowering) and item
7's part of C2 (check.cpp accepts them in a requires, an ensures, a loop invariant and a `check`). The
orchestrator composed refs/tmp/e2-j40 = e2-il47 + the encoder half with the gate OPEN (e2-edg44o's encode.cpp):
it is the audit's snapshot. The worktree's src/vir and src/viper are the il-analyst's and are being edited
again NOW (a fresh instance builds C3): never touch them, and build your lane trees from refs with git
commit-tree, not from the worktree's files.

Task 5, three things, in this order:
(a) Two text changes in the encoder (gate still FALSE in the worktree): the refusal of `owns_range(k + p, n)`
    names its home (M8, record 0065 item 1); the refusal of a new form inside an index in a `check` or a loop
    invariant names M8 and record 0065 items 1 and 7 (the record now says this form stays refused: read item
    7's bullet "The new forms inside an index or a count"). Snapshot refs/tmp/e2-edg45 = e2-il47's tree with
    your closed encode.cpp.
(b) The closed-gate neutrality of the composition on this session's baseline, in lane edg: build; the VIR
    self-test (0 problems; its counts); scripts/rejections.py --base build/e2s3-rejected-base.txt identical;
    scripts/regen_vpr.py and scripts/vprdiff.py against the baseline's regeneration: no existing program's
    .vpr or .map differs. This is the first time the il-analyst's C1/C2 lowering meets the C tests: any
    difference is a finding, reported with the file and the diff.
(c) THE END-TO-END PROBE OF ITEM 7 (plan section 3, item 4), on the gate-open twin refs/tmp/e2-edg45o in lane
    edg, single-file `build/cerastes verify <file> --keep-vpr` runs, both modes: the test-mutator's files for
    item 7 are the programs. From build/m4.5e2/partC-tests/memory/ take ptr_spec_result_add.c,
    ptr_spec_result_order.c, ptr_spec_order_statement.c, ptr_spec_invariant_walk.c, ptr_spec_check_add.c and
    ptr_spec_global_const_offset.c (the positives), and from .../negative/ ptr_spec_result_add_wrong.c,
    ptr_spec_result_add_bound_wrong.c, ptr_spec_diff_no_order.c, ptr_spec_order_negation_wrong.c,
    ptr_spec_invariant_unbounded_wrong.c, ptr_spec_check_add_wrong.c, ptr_spec_order_check_no_leak_wrong.c,
    ptr_spec_global_const_offset_wrong.c and ptr_spec_reject_new_forms.c (copy them to the lane's build/
    directory; do not put them under tests/, do not edit them). For each file and mode report: the outcome
    (verified / the errors with category, line and the FULL message text / rejected with tag and line / an
    internal error with its text), beside the file's registered `expect:` rows, and the path of the kept .vpr
    and .map. A positive with several functions where one fails: say which function. An exit 3 or anything that
    verifies against its registered error row is reported FIRST in your report. Time nothing for a decision
    (the box is loaded by another tenant); a run over ten minutes is stopped and reported.
    The orchestrator writes the user pages from the messages you report, so quote each distinct new message
    text once, exactly as printed.
Report 4 (build/m4.5e2/edg-backend-report-4.md): (a)'s diff in two lines; (b)'s outputs; (c)'s table; the kept
Viper's paths (lane and a local copy under build/m4.5e2/edg/probe45/); your state file ready for a fresh
instance (next: when the orchestrator says C3 has landed, the final refusal in finish_atoms is dropped and the
probe of items 8 to 10 runs).
