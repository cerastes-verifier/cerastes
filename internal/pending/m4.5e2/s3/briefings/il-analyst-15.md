[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs; runs
through Silicon, the self-test and regenerations under build/m4.5e2/local-run.lock; a single file through
Silicon needs no lock.]

Your role is il-analyst, instance 15. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc) and build/m4.5e2/il/c3-mutations.md. Never yours:
src/backend, tests/, scripts/. You are the only holder of your files.

You continue from build/m4.5e2/il-analyst-state.md; read it first (last PROVED snapshot refs/tmp/e2-il71 = C4's
QUANTIFIER half: `forall(f, p + c, ...)`, `&p[c]`, two arguments over one root with the tie reading each
class's offset; the worktree's src/vir and src/viper equal it; next free name e2-il72), then
build/m4.5e2/il-analyst-report-14.md IN FULL ("Left of C4" is your task) and build/m4.5e2/briefings/
il-analyst-14.md (the briefing of C4 as a whole: its reading list and its items 1 to 5 stand for you; read
record 0065 item 10 with both amendment paragraphs, item 7's paragraph on question 510, record 0062 on a `pure`
application's argument, framing and internal parameter-range row, and audit round C-a's finding 1 in
build/m4.5e2/auditor-report-C-a-revised.md). The local baseline for condition (d) is
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/vir (read-only; that
worktree is edg-backend's: never write there). NOTE: src/backend/encode.cpp in the session worktree may change
once while you work (edg-backend puts a finished file there in one cp); it is not yours.

SETTLED SINCE (the orchestrator; record 0065 item 10 is amended to say it): the offset of a quantifier's or an
application's pointer argument is AN INTEGER CONSTANT `c` (your predecessor's narrowing stands: `p + k` with a
variable is refused, M8, with its rejection case; the record's `c` was always the constant of the staged tests).

YOUR TASK IS THE REST OF C4:
 1. THE `pure` APPLICATION'S POINTER ARGUMENT AT A CONSTANT OFFSET (`g(p + c, ...)`, `g(&p[c], ...)`,
    `g(a + c, ...)`, `g(&a[c], ...)`), in a contract of an ORDINARY function, a `check` and a loop invariant:
    apply_node (the loud helper no_elem_addr_argument goes), apply_conjuncts, apply_frame, apply_check,
    apply_inv (its `base->kind != Var` test), the argument's own obligations (null, the bound: item 7's value
    form), the callee's `reads_range(a, m)` framed at [offset_of(root) + c, offset_of(root) + c + m) against
    the held range (which may itself be at an offset: instance 12's framers), the internal parameter-range
    row, the rows in source terms with the argument spelled as written, apply_site_forall (an application
    under a quantifier with an offset argument: built or refused with its case; say which and why).
 2. AUDIT FINDING 1 (round C-a): a NON-READING `pure` function applied to `p + c` (the callee reads nothing
    through the parameter) must verify or draw a user row, never an internal error.
 3. QUESTION 510: a global or `static` array plus a constant as a quantifier's or an application's argument in
    a `check` or a loop invariant (`check(forall(nonneg, g + 1, 3))`): built for both; in a contract a global
    root stays refused (your predecessor's rejection case).
 4. check.cpp's texts (about L6394 and the others your predecessor's report names) that blame M4.5f1 for an
    ORDINARY function's contract: corrected; a `pure` function's OWN requires and ensures keep the M4.5f1
    refusal with its case.
 5. The cases your predecessor did not write: `p + c` over a pointer to STRUCTURES as a quantifier's or an
    application's argument (what refuses it and where; a rejection case); a quantifier at an offset in a LOOP
    INVARIANT (positive and twin); the R3 case (a `forall` whose function's contract reads `*(p - 1)`: the
    Sub slot in f__wf's quantifier-ghost tie; the auditor's program for it is build/m4.5e2/audit-C-b/p/
    c3_r3.c: use it); `out-of-bounds` at the argument (`forall(f, a + 5, n)` over `int a[4]`); what VIR you
    see for C++'s `&*(p + c)` if a self-test case can show it (else say it is the encoder's).
 6. The staged C tests that wait for this step (READ ONLY): build/m4.5e2/partC-tests/memory/
    ptr_spec_apply_noread.c, ptr_spec_check_base_offsets.c (use_apply, tail_sum), ptr_spec_global_const_offset.c
    and their twins under memory/negative/ (ptr_spec_apply_*): write a self-test case per shape they use.
Each built site: ONE dropped-offset mutation that FAILS A NAMED CASE IN SILICON (the application's frame
without the argument's offset; the argument's value without it); extend build/m4.5e2/il/c3-mutations.md (rows
C4-A*). THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE: (d) over the baseline's 3,738 cases, with a command
whose errors are visible.

Snapshots from e2-il72, five conditions RUN locally each time; snapshot first when an application at `p + 1`
verifies in a contract and in a check with its framing twin failing and finding 1's program no longer stops.
Hand back at a proved snapshot when your context passes about 35 minutes, with the state file exact (what is
built, what is left of C4).
Report 15 (build/m4.5e2/il-analyst-report-15.md): snapshot rows with the five conditions' outputs; cases by
name; what stays refused with the text and home of each; the mutation rows; every run with its command, as
"local"; questions (fail closed or unsound first); your token count.
