[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is il-analyst, instance 1. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, the session's selftest_cases43.inc; session 2 used 42). Never yours:
src/backend, tests/, scripts/. You are the only holder of your files. Your lane is ~/cerastes-e1e2/il.

Read: the plan's sections 3 (the method), 5.2 (the facts and the five traps of Part C) and your column of
section 8 for Part C; record 0065 items 7 to 10 with their amendment and S52 paragraphs; record 0060 items 3, 4,
8, 9 and 11 (the range atom, its Viper meaning, the call rows, the return rows, the loop place);
internal/pending/m4.5e2/s2/partC/README.md; internal/pending/m4.5e2/s2/edg-backend-report-5.md sections 0 and 4
(how the encoder holds the offset today; the gate table: what has nothing behind it) and
edg-backend-report-3.md section 5; internal/pending/m4.5e2/s2/il-analyst-state.md.

THIS INSTANCE'S TASK IS THE RE-SURVEY AND THE CONSUMER LIST. It ends in a report, with NO change left in src/
(the experiment below is reverted before you hand back; a fresh instance builds C0 from your report).

Part 1, the re-survey (plan section 6, item 6): re-locate by function name, at this tree, every lowering and
checker site of plan section 5.2 ("Rejections today" backstops in check.cpp, "Keys", "What exists to build on")
and of your column's sub-steps C1 to C4 in section 8. A table: site, function, line now, what Part C does there.

Part 2, the offset's VIR shape and its consumers. Settled with the advisor (question 513; unsound if a consumer
is missed, because spike S52 (a) showed Silicon is no backstop for a pair of range atoms at different offsets):
- THE SHAPE: the offset is a new operand of the range Atom (AtomKind::OwnsRange / ReadsRange); the atom's base
  stays the bare Formal of the parameter, so everything keyed by the parameter (vir::atom_place, range_param,
  check.cpp's range_sites, atom_partners) keeps the one-range-atom-per-parameter key. An absent offset is zero.
  An element atom (`owns(p[i])`) is the range atom with offset i and count 1 (record item 9).
- THE WEAKNESS of that shape: a consumer nobody listed silently reads offset zero. So the list of consumers is
  NOT built from the record's eight names or from a grep. Build it with the compiler: in a throwaway edit,
  change the type or the name of what consumers read as a range atom's base and bounds (for instance make the
  accessors of the base and the count go through one new accessor, or rename the fields), compile, and take
  every error as a reader. Save the compiler's list (build/m4.5e2/il/consumers-compile.txt), then revert.
- Check that list against these, which the record does not all name, and say for each where it is or that it
  does not exist: the partner tests (encoder side is edg-backend's; yours: the lowering's partner match and
  vir.cpp's atom_partners); the call rows (shape row, marked rows, flags, type range, amounts); the call's
  SEPARATION rows (range against cell, range against range); the "x in range r" SUM TERMS at calls, at returns
  and at loops; the return rows; the f__wf framing interval and the partners-by-path row; the loop's range place
  (bounds at entry values) and the cell place's "not inside r" guard; the entry case splits; the markers
  (ref_to_uninit, must_init over a range); owning(n)'s merge; the Sequencer's INTERVAL TEST for a call beside an
  access (a missed offset there loses an `unsequenced` row); range_atom_value and the range leaves for a
  structure pointee; Part X's struct_pointer_rows; the pure-function and quantifier paths that read a range
  (forall framing against a range atom: record 0061's read classes).
- For each consumer: function, line, what it reads (base, lower bound, upper bound, count), and what C0 does
  there first: "internal error on a non-zero offset, with self-test case <name>" (the default for every one) and
  what C3 then builds. This table is the work list of C0 and C3 and goes to audit round C-b; at C3 each consumer
  gets one dropped-offset mutation that fails a named case.

Part 3, C0's plan for the five traps of plan section 5.2 and for "what has nothing behind it in check.cpp once
the gate opens" (handoff section 3, first block, third sub-bullet; reports 3 and 5): for each, the check.cpp
rule or the loud lowering site you propose and the self-test case that reaches it: a function's `decreases` and
a loop measure with the new forms (they open with Part D: refused until then, question 490; the checker cannot
tell a `decreases` from a `requires`, so say what can stand behind it); a non-parameter base of the value form
in a contract; `&m[k]` of a row pointer as a value; the forms inside a count or an index; the partner match;
owning(n)'s merge; the tie of two quantifier arguments over one root. Also audit note 10 of session 2: the stale
comment at struct_pointer_rows in lower.cpp about `void *` parameters (C0 corrects it).

THE EXPERIMENT NEVER TOUCHES THE WORKTREE'S src/: edg-backend edits and builds in the same worktree at the same
time. Copy src/ to build/m4.5e2/il/x/src/, make the throwaway edit there, and compile the affected translation
units of the copy with -fsyntax-only, taking each command from build/cmake/compile_commands.json with the
include paths pointed at the copy (src/backend/encode.cpp included: its errors tell edg-backend's readers too).

Runs: none on the box are needed for this task (the compile experiment is local and outside the build tree). If
the lane il is not shipped yet ("LANE il READY" in build/m4.5e2/edg-backend-state.md), that does not block you.

Report 1 (build/m4.5e2/il-analyst-report-1.md): the re-survey table; the consumer table with the compiler's
list beside it and every site the compiler found that the briefing's list did not name (and the reverse);
C0's plan with case names; the proposed VIR change in a few lines (the field, the Builder, the printer, the
structural equality, what check.cpp's Atom rule tests for the offset: an Int expression over parameters and
constants, as the count); questions. `git status --short` must show no change under src/ when you hand back.
Your state file ready for a fresh instance.
