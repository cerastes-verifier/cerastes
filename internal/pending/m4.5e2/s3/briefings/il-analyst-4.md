[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is il-analyst, instance 4. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc). Never yours: src/backend, tests/, scripts/. You are
the only holder of your files. Your lane is ~/cerastes-e1e2/il; the baseline of the VIR self-test's output is
~/cerastes-e1e2/base/build/e2s3-base/vir. The box table in force is `window` until 05:00 UTC.

You continue from build/m4.5e2/il-analyst-state.md; read it first (it names the last proved snapshot, C0b's,
and the snapshot procedure), then build/m4.5e2/il-analyst-report-1.md section 1 (the re-survey: the sites of
item 7 by function and line; finding 2: a `check` is lowered with cmode_ == None, so the bit annot_ exists).
Read record 0065 item 7 IN FULL with every amendment paragraph (sessions 2 and 3; the record's last commit is
48fb3ee5), items 2 to 5 for the code rows the forms draw (the term of p ± i, the rows of a difference and of an
ordering), record 0037 items 7 and 12 (f__wf: how a contract's obligations become rows; `==` in a contract is
identity) and record 0060 item 5's first paragraph; the plan's section 3 items 1 and 2, section 5.2's traps 1,
2 and 4, and your column of section 8 for Part C (C1 and C2). edg-backend's encode.cpp in the worktree holds
the encoder half with its gate closed: build with it, never put it in your snapshot.

YOUR TASK IS C1 AND THE ITEM 7 PART OF C2: pointer arithmetic, differences and orderings AS VALUES in a
requires, an ensures, a loop invariant and a `check` (record item 7). Nothing of items 8 to 10 (a range atom at
an offset, an element atom, a quantifier's or application's offset argument): their loud sites of C0 stay.

C1 (lower.cpp), in proved sub-steps, each a snapshot (names continue after the state file's last):
 C1a. elem_addr (the Add and Sub forms and &p[e]) in the contract modes: the term is item 2's; the null row and
      the bound row are OBLIGATIONS OF THE POSITION: rows of f__wf under the clauses before them for a requires
      and an ensures (as a conversion's row is: internal/encoding.md, the f__wf section), with no liveness row
      (a contract has no heap); at a call and at a return the contract's term is written over the argument with
      the base bound to a local first where a trigger would otherwise hold `+` (the precedent is the binding of
      a range atom's base, record 0060 item 8).
 C1b. the same forms in a loop invariant (an obligation line of the invariant: "this loop invariant forms
      `p + i` before the start or beyond one past the end of the object `p` points into", category
      out-of-bounds; the null row likewise) and in a `check` (check rows at the check's line). In a `check` and
      an invariant the bases are the code's (a parameter, a local pointer, a named local array, a global or
      static array: `q == g + 1`); say in your report what the liveness row does there today and keep it.
 C1c. binary(): AN ORDERING COMPARISON IN AN ANNOTATION IS A STATEMENT, NOT A CHECK: `p < q` means "both
      non-null, in one object, and offset_of(p) < offset_of(q)", and draws NO row, in a requires, an ensures,
      an invariant and a `check` (the bit annot_ tells a check from code). So `!(p < q)` does NOT give
      `q <= p`: a case must fail on exactly that. `==` stays identity. THE BIT MUST NOT LEAK: a comparison in
      code after a `check` (and inside the same function as a contract) still draws the code's
      pointer-comparison row; a case for it (a code `p < q` over two objects after `check(p <= q)` still
      reports). S51 (c) showed that the ordering's meaning alone does not carry WF: do not add WF to it (record
      item 13 is Part D's).
 C1d. PtrDiff in an annotation: the offsets' difference, with the one-object row as an obligation of the
      position (pointer-comparison): a row of f__wf, an invariant's obligation line, a check row. The result's
      overflow row follows the code's (say what you built and why).
C2, item 7's part (check.cpp): lift, for exactly the forms C1 built and exactly the positions it built them in,
the refusals that stand today ("not accepted yet (record 0065 item 7: Part C)" for an ElemAddr value, a PtrDiff
and a pointer ordering outside Body, LoopCond and Assert). EVERYTHING C0a refused stays refused: a measure and a
function's decreases (Part D), a pure function's body and own contract (M4.5f1), a contract's count, offset,
index and trailing quantifier argument, an index in a check or invariant (the encoder refuses it; keep whatever
check.cpp has), `old` over a new form, a value form in a contract over a base that is not a Formal, a row
pointer. Two gaps edg-backend found, to close in check.cpp now with a rejection case each: `owning` on a
parameter whose range atom has a non-zero offset (only the encoder refuses it today), and a CONSTANT NEGATIVE
offset in a quantifier's or pure application's pointer argument (ElemAddr argument with a negative constant
index: refused; it stays behind C0b's loud site until C4 anyway).
Cases e2c1_* in selftest_cases43.inc (a define function of their own): for each position (requires, ensures,
invariant, check) a positive and a failing case for the value form's bound row, for the difference's one-object
row, and for the ordering as a statement (`p <= q && q <= p + n` places q; the negation case; the leak case);
`result == p + i` used by a caller; a null base.

Each snapshot needs the five conditions RUN: (a) the local compile through the build lock and
scripts/format.sh --check on your files (selftest_cases43.inc is untracked: the pinned clang-format by hand);
(b) the VIR self-test, 0 problems, its two counts; (c) the sub-step's new lowering cases through
scripts/run_tests.py --expect-passed <n> in lane il over a directory holding exactly them; (d) every older
self-test output byte-identical to the previous snapshot's (C1 and C2 change no existing program's Viper: any
difference is a finding; a C0 case that pinned a refusal you now lift is removed or re-pointed BY NAME in your
report); (e) one mutation that makes a named new case fail: for C1a the bound row dropped from f__wf; for C1c
the "one object" conjunct dropped from the ordering's statement, and annot_ left set after a check (the leak
case must then fail); for C1d the one-object row dropped.

Your context will not hold all four sub-steps: hand back at a snapshot when you pass about 35 minutes, with the
state file exact (what is built, what the next sub-step is, which cases exist). Report 4
(build/m4.5e2/il-analyst-report-4.md): the snapshot rows with the five conditions' outputs, the cases by name,
the sites changed by function, every C0 case removed or re-pointed, questions (say first whether fail closed or
unsound), your token count. Write each snapshot's name into the state file the moment it lands: the audit
(round C-a) and edg-backend's end-to-end probe start from it.
