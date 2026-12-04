[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation, at most 8 jobs; runs
through Silicon, the self-test and regenerations under build/m4.5e2/local-run.lock; a single file through
Silicon needs no lock.]

Your role is il-analyst, instance 14. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc) and build/m4.5e2/il/c3-mutations.md. Never yours:
src/backend, tests/, scripts/. You are the only holder of your files.

You continue from build/m4.5e2/il-analyst-state.md; read it first (it names the last PROVED snapshot, the
end of C3: every consumer of a range atom's offset built or a guard; and the next free name), then
build/m4.5e2/il-analyst-report-13.md and -report-12.md. Read record 0065 ITEM 10 IN FULL with both amendment paragraphs and item
7's paragraph on a global or `static` array plus a constant (question 510) (the record's last commit is
c99197b3); record 0061 as far as it defines a quantifier's read classes, the T2 binders, the tie between two
classes over one root and `f__wf` variant M; record 0062 on a `pure` application's argument, its framing and
its internal parameter-range row; spike S52 (e) (internal/pending/m4.5e2/s2/partC/README.md names its
fixtures and the two mutants that verified a false claim); and audit round C-a's finding 1
(build/m4.5e2/auditor-report-C-a-revised.md: an exit 3 when a NON-READING `pure` function is applied to
`p + c`). The local baseline for condition (d) is /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/
m4.5e2-s3-local/build/e2s3-base/vir (read-only).

YOUR TASK IS C4, RECORD 0065 ITEM 10: THE QUANTIFIER'S AND THE `pure` APPLICATION'S POINTER ARGUMENT AT AN
OFFSET. The pointer argument of `cerastes_forall` and of a `pure` application may be `&a[c]`, `&p[c]`, `a + c`,
`p + c` over a base the position already accepts, `c` reading no memory; the read class's base is THE ROOT and
the offset joins the index: `i = q0 - offset_of(base) - c`.
 1. check.cpp: lift the refusals of the four forms in `forall_shape` and in the application's argument rules,
    in the positions item 10 accepts (a contract of an ORDINARY function, a `check`, a loop invariant). Keep
    refused, each with its rejection case and the right home in its text: `p - c` as the argument (M8);
    C++'s `&*(p + c)` (M8; C23's front end folds it to `p + c`: no VIR difference for you, say what VIR you
    see); a constant negative `c` (the encoder refuses it at the C line; your backstop); `&x` of a cell; every
    base item 7's amendment leaves rejected; the forms in a `pure` function's OWN requires and ensures
    (M4.5f1). THE TEXT at check.cpp about L6354 blames "M4.5f1's" for `p + c` as an application's argument in
    EVERY contract: that is the wrong home for an ordinary function's contract (there the form is now built);
    correct it. The texts that say item 10 is "built by M4.5e2's Part C" become true with this step: re-read
    each.
 2. lower.cpp: the loud helper no_elem_addr_argument (forall_expr, apply_node) goes. Build:
    - a quantifier whose pointer argument is at an offset: the read class over the root, the index with the
      offset, the trigger over the root's slot unchanged, the framing of every read against the held range
      (which may itself be at an offset: instance 12's framers), the bound and flag rows, `f__wf` variant M;
    - TWO POINTER ARGUMENTS OVER ONE ROOT (`forall(f, p, p + 1, n - 1)`): the tie between the classes' slots
      reads EACH argument's offset: `q1 == offset_of(p) + c1 + (q0 - offset_of(p) - c0)` under the
      multi-trigger over the root. S52 (e): with the second class's offset dropped from the tie, or with no
      tie, a FALSE claim verifies. This is the one place of this step where a miss is UNSOUND. Its mutation
      ("the offset dropped from the tie", for each of the two classes) must FAIL A NAMED CASE IN SILICON, and
      the case must be the false claim of the spike (a twin that would verify if the classes were
      independent);
    - a `pure` application whose pointer argument is at an offset, in a contract, a `check` and a loop
      invariant: the argument's value, the callee's `reads_range(a, m)` framed at [offset_of(p) + c,
      offset_of(p) + c + m) against the held range, the internal parameter-range row, the rows in source
      terms with the argument spelled as written;
    - AUDIT FINDING 1: a NON-READING `pure` function applied to `p + c` (the callee reads nothing through the
      parameter) must verify or draw a user row, never an internal error; with the value form's own
      obligations (null, the bound) at the argument;
    - a global or `static` array plus a constant as the argument in a `check` or an invariant (question 510).
 3. Cases e2c4_*: positives for each of the above in each position; twins, ONE error each unless the record
    says otherwise: a quantifier over `p + 1` claiming an element below the base's offset; the false claim of
    two arguments over one root; an application at `p + 1` whose callee reads one past the held range
    (`permission`, the framing row); the argument formed outside the object (`out-of-bounds` at the argument);
    a caller that does not establish the quantified fact at the offset. One case for mutation R3 of
    instance 7's table (the Sub slot in `f__wf`'s quantifier tie: a `forall` whose function reads `*(p - 1)`).
    `p + c` over a pointer to STRUCTURES as a quantifier's or an application's argument: say what refuses it
    today and where (M4.5e3 builds quantifiers over members), with a rejection case.
 4. The staged C tests show the programs the session expects (READ ONLY, never edit: the test-mutator's):
    build/m4.5e2/partC-tests/memory/ptr_spec_forall_*.c, ptr_spec_apply_*.c, ptr_spec_check_base_offsets.c,
    ptr_spec_global_const_offset.c and their twins under memory/negative/; build/m4.5e2/edg-backend-report-9.md
    section (b) lists the 15 files that wait for this step with the refusal each one meets today.
 5. `grep -c C3-PENDING src/vir/lower.cpp` must be 0 (or one comment that names no pending work: reword it).
Each built site: ONE dropped-offset mutation that fails a named case IN SILICON; extend
build/m4.5e2/il/c3-mutations.md (rows C4-*). THE ZERO FORM'S TEXT DOES NOT CHANGE BY ONE BYTE: (d) over the
baseline's 3,738 cases, with a command whose errors are visible.

Snapshots from the state file's next free name, five conditions RUN locally each time. Snapshot first when a
quantifier at `p + 1` verifies with its twin failing AND the two-argument tie's false claim fails with its
mutation verifying it; then the application; then the rest. Hand back at a proved snapshot when your context
passes about 35 minutes, with the state file exact (what is built, what is left of C4).
Report 14 (build/m4.5e2/il-analyst-report-14.md): snapshot rows with the five conditions' outputs; cases by
name; the tie as emitted (quote the line) and its two mutations' FAIL lines; what stays refused, with the text
and home of each; the mutation table; every run with its command, as "local"; questions (fail closed or
unsound first); your token count.
