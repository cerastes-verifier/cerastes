[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box" below and in common.md: the box is down and your runs are local, at most 8 jobs.]

Your role is edg-backend (instance 4). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, scripts/box_lane.sh, scripts/check.sh, the lanes, every composed snapshot, end-to-end probe, joined proof
and flip proof, internal/encoding.md and the developer guide's paragraphs. Never yours: tests/, scripts/lint_*,
scripts/testdata/, src/vir, src/viper (the il-analyst is editing them in the worktree right now: never check
out, restore or edit them).

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-4.md
(your predecessor's end-to-end probe of item 7; refs/tmp/e2-edg45 is the closed encoder on the il-analyst's
e2-il47) and build/m4.5e2/auditor-report-C-a.md (audit round C-a: read "Findings" 1 to 4 and 8, the table of
item 8 and "Messages not in source terms"). The record's last commit is 3915a8a5: read record 0065 item 7's
bullets on a global array plus a constant (question 510: "An integer constant folded from addresses stays
refused"), on the new forms inside an index or a count (question 515) and on the difference's one row
(question 522).

Task 6, in this order:
(a) A LOCAL LANE, because the box is down and the session's worktree holds the il-analyst's work in progress:
    a second worktree /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local (git worktree
    add --detach, at a snapshot ref; submodules with `git submodule update --init --reference` against the main
    checkout's stores /home/mborland/Documents/cerastes/cerastes/.git/modules/third_party/{edg,silicon,vlibc},
    then `silver` inside silicon against .../silicon/modules/silver; then scripts/bootstrap.sh there, about
    four minutes; keep its log in build/m4.5e2/local-lane-bootstrap.log). It plays the part of lane edg: you
    check out a composed snapshot there detached (`git -C <it> checkout -q -f --detach <ref>`), build with
    `cmake --build build/cmake` there, and run single-file probes with ITS build/cerastes. Write "LOCAL LANE
    READY at <ref>" into your state file. Nothing else builds in it while a probe runs.
(b) The encoder's fixes after audit round C-a (gate kPointerArithmeticAnnotations stays FALSE in the session
    worktree's encode.cpp; your snapshots are composed on the il-analyst's last PROVED snapshot, refs/tmp/e2-il53):
    1. Finding 3 (two verdicts for one expression; record: these stay refused): an ORDERING or a DIFFERENCE in
       an annotation (a requires, an ensures, an invariant, a check) whose two operands are both addresses of
       objects with static storage at constant offsets, i.e. what the front end MAY fold to an integer constant
       (`&g[1] < &g[2]`, `g + 1 < g + 2`, `&g[3] - g == 3`, `&gs.x < &gs.y`), is refused in every shape and in
       both modes, whether the front end folded it or not, with the text of the folded form (M8, record 0065
       items 1 and 7; question 478). Say exactly what test decides "may fold" and show that `q < g + 2` with a
       local pointer q, and `g + i < g + n` with variables, are NOT refused.
    2. Finding 4, your side: `&p[e]` AS A VALUE (not as the place of a read) inside a contract's index, count,
       an atom's offset and a quantifier's trailing argument, in a `pure` function's own contract and in a
       function's `decreases`, gets the same refusal as `p + i` there (contract_element_value has no no_read
       test today). The il-analyst adds the check.cpp rule behind it.
    3. "Messages not in source terms": `p + -1` (a constant negative operand of the value form) is spelled as
       written in the row's message instead of "the address of an element"; the C++ text for a `bool` index
       (`a[p < q]`: "the index of "a" has type "char"") if it is yours and one line; say what you leave.
    Snapshots refs/tmp/e2-edg46 (closed: e2-il53's tree with your encode.cpp) and e2-edg46o (gate open).
(c) Probes in the local lane on e2-edg46o, single files, both modes, each outcome with its first message:
    - finding 3's forms alone, as a first and a later conjunct, in an invariant (all refused now, one verdict);
      the non-refused neighbours of (b)1;
    - finding 4's forms (the auditor's r20, r20c, r20g shapes: `&p[e]` inside an index and a trailing argument);
    - the auditor's unrun probe /tmp/claude-1000/s/074123931779/scratchpad/p/q05_510_values.c (copy it into
      build/m4.5e2/edg/probe46/; it tests that a folded `g + c` has the value of its original);
    - ONE probe the orchestrator needs before it writes a sentence for the owner (it is CODE, Part A's, not an
      annotation form): `long d(const int *p, const int *q) CERASTES_REQUIRES(cerastes_live(p) &&
      cerastes_live(q) && p <= q) { return q - p; }` and the same with `cerastes_reads_range(p, n) && p <= q &&
      q <= p + n`. Report exactly what each prints (the claim to test: with only an ordering to say "one
      object", the code's overflow row of the difference cannot be proved, because nothing bounds an object's
      length);
    - finding 1 is NOT yours to fix (the il-analyst's C4 builds the argument forms), but confirm on e2-edg46o
      what `pick(p + 1, 0)` over a non-reading `pick` prints today in a requires and in a check.
(d) NOT RUN while the box is down, and listed so in your report with the exact commands for later: the
    closed-gate neutrality of e2-edg46 (rejections.py --base, regen_vpr.py with vprdiff against the baseline).
    Do not make a local baseline.
Report 5 (build/m4.5e2/edg-backend-report-5.md): the local lane (path, ref, how to use it); (b) by function;
(c)'s table; (d)'s commands; your state file ready for a fresh instance.
