[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is il-analyst, instance 2. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, the session's NEW selftest_cases43.inc). Never yours: src/backend, tests/,
scripts/. You are the only holder of your files. Your lane is ~/cerastes-e1e2/il (shipped and built at the base;
the baseline of the VIR self-test's output is ~/cerastes-e1e2/base/build/e2s3-base/vir).

You continue from build/m4.5e2/il-analyst-state.md; read it first, then build/m4.5e2/il-analyst-report-1.md
sections 2 (the VIR shape), 3 and 7 (the consumer table, ids V*, K*, L1 to L26) and 4 (C0's plan with its case
names). Read also: the plan's section 3 items 1 and 2 (proved sub-steps, the five conditions; silent sites
first) and section 5.2's five traps; record 0065 items 7 to 10, each with its paragraphs "Amended before Part C's
code" of sessions 2 AND 3 (item 8's session 3 paragraph is the rule for the offset operand and its consumers);
internal/pending/m4.5e2/s2/il-analyst-state.md for the snapshot and lane procedure that worked (a snapshot is a
commit of your files only on the branch tip, made with a temporary index; src/backend/encode.cpp in the
worktree is edg-backend's and holds its closed-gate encoder half: build with it, never put it in your snapshot).

YOUR TASK IS C0, Part C's first sub-step group: "silent sites first". The encoder's gate stays closed and its
final refusal of an atom with an offset stays; after C0 nothing new is accepted anywhere. C0 makes every site
either refuse (a check.cpp rule) or fail loudly (an internal error in the lowering), each with a self-test case
that reaches it, so that C1 to C4 lift refusals one at a time. Build it as your predecessor's plan (report 1
section 4 and the state file's "Next") says, in proved sub-steps of 15 to 45 minutes, in this order:

C0a (vir.h, vir.cpp, check.cpp; snapshot refs/tmp/e2-il40):
- the offset operand: Expr::c of a range Atom (null = absent = zero), Builder::range_atom(..., offset =
  nullptr), range_offset(), range_offset_is_zero(), same_range_offset() (absent equals a constant 0; two present
  offsets by same_pure_expr), atom_partners comparing offsets;
- check.cpp: range_atom_operands' rule for the offset (the count's test; a Formal base only; Requires or Ensures
  only; never on an implicit atom; a CONSTANT NEGATIVE offset refused, as the encoder will refuse it: question
  512); a marker (ref_to_uninit, must_init) on a parameter whose range atom has a non-zero offset refused for
  now (C3 builds it: record item 8 says markers follow the bounds); the in_measure_ flag (measure(): the new
  forms refused in a function's decreases and in a loop measure with a text naming Part D; p[e] and *p there
  unchanged, with the positive case); the value form in a contract admitted over a Formal pointer operand only
  (no global, member, row, result base; no &m[k] of a row pointer); the new forms refused inside a contract's
  count, offset operand, index and a quantifier's trailing argument (in_count_); the `pure` function's own
  requires/ensures and body (M4.5f1 text); `old` over a pointer-valued Add/Sub element address;
- the cases e2c0_* of report 1 section 4, items 1 to 6, 8 and 9, in src/viper/selftest_cases43.inc.

C0b (lower.cpp; snapshot refs/tmp/e2-il41, or two snapshots if it runs long):
- every E row of the consumer table (report 1 sections 3 and 7: L1, L3, L4, L5, L7, L8, L9, L10, L14, L15, and
  the e5 rows: register_access, inv_interval_frame, inv_range_chain, inv_framing_any, rp_slot, range_row_amount,
  range_marked_rows, L22 to L24) becomes an internal error when the range atom it reads has a non-zero offset
  (a quantifier argument that is an element address, for L15 and fq_slot_from), each with the case the report
  names. Put the test where the atom is turned into what the helpers consume (the S build, Acc::Atom,
  RangePlace, ApplyConj), so that a helper can never see an offset it does not know;
- the functions report 1 lists as NOT READ (entry_checks, exclusive_pair, cov_of, leaf_cover_read,
  closure_cover, the array-part functions, L26; the 90 functions section 7 relabelled): READ each now and put it
  in the table as "reads the base or bounds of a range atom: E with case <name>" or "does not: because <one
  line>". A function you cannot decide gets the internal error;
- the stale comment at struct_pointer_rows (report 1 section 4 item 10; audit note 10 of session 2);
- the lowering bit `annot_` for a `check` (report 1 section 1 finding 2) is declared and set here but READ BY
  NOTHING yet: C1 uses it. The existing loud sites for the ordering and the value form outside code stay.

How a case pins an internal error of the lowering: read how session 1's first sub-step of Part A did it (the
e2a_ trap cases in src/viper/selftest_cases40.inc and their expectation form in selftest.cpp); if no existing
form can expect a lowering internal error on an input check_program accepts, add the smallest form that can,
and say so in the report.

Answers to your predecessor's questions:
- Q1: yes. Record item 7's positions are a requires, an ensures, a loop invariant and a `check` (the cerastes
  annotation); C's assert() stays code. In all four the ordering is a statement. Nothing of it is built in C0.
- Q2: as proposed (refused in check.cpp now, built at C3).
- Q3 (a new form inside an index or count in a `check` or an invariant, e.g. a[q - p]): OPEN with the advisor.
  In C0 refuse the new forms in a CONTRACT's count, offset, index and trailing quantifier argument only; leave a
  check's and an invariant's index as it is today (whatever refuses it today still does).
- Q4: Expr::c, as proposed. Add the REQUIRED `off` parameter to the range helpers at C3, not now.
- Q5: yes, check.cpp refuses a constant negative offset too.
- Q6 (the dynamic experiment): OPEN with the advisor; do not run it in this instance.
- Q7: yes, C4 follows the record (the class's base is the root; the offset joins the index; the tie as record
  item 10 writes it). Not in C0.
- Q8: above ("How a case pins an internal error").

Each snapshot needs the plan's five conditions RUN: (a) the local compile through the build lock and
scripts/format.sh --check on your files; (b) the VIR self-test with 0 problems and its two counts; (c) the
sub-step's new cases through scripts/run_tests.py --expect-passed <n> in lane il over a directory that holds
exactly those cases; (d) every older self-test output byte-identical to the baseline's (C0 changes no existing
case's Viper: any difference is a finding, named); (e) one mutation of your new code that makes a named new case
fail (for C0a: atom_partners ignoring the offset; for C0b: one consumer's internal error removed).

Hand back after C0a's snapshot if C0b would not fit your context (it is the larger half); say so, with the
state file exact. Report 2 (build/m4.5e2/il-analyst-report-2.md): the snapshot table's rows with the five
conditions' outputs, the cases added by name, the sites changed by function, the completed consumer table (every
row decided), anything a case showed that the plan did not expect, your token count.
