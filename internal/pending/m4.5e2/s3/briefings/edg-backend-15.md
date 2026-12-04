[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is edg-backend (instance 15). Yours: src/backend/**, the local lane, every composed snapshot and
joined proof, internal/encoding.md. Never yours: tests/, scripts/lint_*, src/vir, src/viper, doc/ pages other
than dev/.

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-14.md
(the join e2-edg56 and its proof) and build/m4.5e2/il-analyst-report-17.md: the checker was fixed once more
after audit round three (refs/tmp/e2-il75: a refusal in apply() for a `pure` application at an offset whose
callee's quantified clause has a read the bound variable does not index; a refusal of an atom's
constants-only offset the checker's evaluator cannot compute; two self-test cases removed; a text). The
encoder did NOT change (the session worktree's src/backend/encode.cpp is still blob 6d6388e9). The orchestrator
has cut refs/tmp/e2-j43 (4aa7a2f4) = e2-il75's tree + that encoder = the session worktree's src/.

Task 17:
(a) THE JOINED PROOF AGAIN, on refs/tmp/e2-j43, in the lane (check it out there, build, status clean), against
    the local baseline with proof-local.sh (tag e57): the VIR self-test (0 problems; the baseline's 3,738
    cases' files byte-identical); the regeneration (7,832 identical); the rejection corpus: the differing
    runs must be EXACTLY the 22 runs of report 14 (Flips C's six files, the four staging pins of question
    501, range_struct_reject_later.c's L26, L33, L45): `diff` your e57 rejection record against report 14's
    e56 record (the lane's build/e2s3-e56/rej.txt): it must be EMPTY; if not, every differing line FIRST,
    with the program (the two new checker refusals could only meet a form that did not exist at the base:
    an application at an offset, an atom at an offset; a line that differs is an invariant 1 matter: change
    nothing).
(b) internal/encoding.md (yours; in the session worktree, uncommitted): (i) ONE WRONG SENTENCE of your
    predecessor's §3 text: "Return rows, `f__wf` framing, the loop's range place ..., the markers and
    `owning(n)`'s merge follow the bounds; none stays refused at an offset": `owning(n)` on a parameter
    beside a range atom at an offset on the SAME parameter IS refused by the encoder (audit round C-b's
    probes r46, r47; record 0065 item 8's "As built" says so now; the staged pin
    tests/memory/negative/ptr_spec_reject_owning_n_offset.c): correct it; (ii) add what round three changed:
    the application's refusal (X1), the constants-only offset rule with the outcomes that change per mode
    (il-analyst-report-17.md section 3's table: quote it), `c + p` as a quantifier's or application's
    argument accepted (record item 10's "As built": one node, identical Viper); (iii) grep your text for
    every statement about what is refused or accepted and check each against record 0065 items 7 to 10 as
    they are now in the session worktree (commit 30496237 plus an uncommitted paragraph on question 539):
    list any other disagreement.
(c) Leave the lane at e2-j43, built, clean: "LOCAL LANE AT e2-j43 (the joined tree), built" in your state file.
Report 16 (build/m4.5e2/edg-backend-report-16.md): (a)'s three parts with the diff's result FIRST; (b)'s edits;
every run with its command, as "local".
