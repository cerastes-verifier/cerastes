[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is il-analyst, instance 3. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc). Never yours: src/backend, tests/, scripts/. You are
the only holder of your files. Your lane is ~/cerastes-e1e2/il (clean at refs/tmp/e2-il42); the baseline of the
VIR self-test's output is ~/cerastes-e1e2/base/build/e2s3-base/vir. The box table in force is `window`.

You continue from build/m4.5e2/il-analyst-state.md; read it first, then build/m4.5e2/il-analyst-report-2.md
(C0a as built and proved: refs/tmp/e2-il42; section 6 is its plan for C0b) and build/m4.5e2/il-analyst-report-1.md
sections 3 and 7 (the consumer table). Read record 0065 item 8 with its paragraph "Amended before Part C's code
(session 3 ...)" (the record's last commit is a451ef9f), and the plan's section 3 items 1 and 2. edg-backend
edits src/backend/encode.cpp in the same worktree: build with it, never put it in your snapshot (a snapshot is
your files only, on the branch tip, with a temporary index). Snapshot names continue at refs/tmp/e2-il43.

YOUR TASK IS C0b, THEN THE MARKER EXPERIMENT. After it, still nothing new is accepted anywhere.

C0b (lower.cpp; snapshot e2-il43, or 43 and 44 if it runs long):
- your predecessor's plan (report 2 section 6): one helper beside internal_error, range_count(atom, site), that
  raises an internal error naming its site when the atom's offset is non-zero and returns the count; every count
  read of a range atom in the lowering goes through it; a case per site, in the `rh` (Where::Hook) form, naming
  the site string in must_contain; the mutation puts one site's call back to the raw read and a named case fails;
- BASE-ONLY READERS. range_count catches a consumer that reads the count. A consumer that reads only the BASE of
  a range atom (a first-slot amount, a slot of the base, a place's key turned into a bound: report 1's
  range_row_amount, rp_slot, register_access through Acc::Atom, inv_interval_frame, inv_range_chain,
  inv_framing_any, range_marked_rows, the cell place's "not inside r" guard, the "x in range r" sum terms, the
  separation rows) is not caught by it. Give those the same loud test where the atom is turned into what they
  consume (the S build, Acc::Atom, RangePlace, ApplyConj: a carrier made from an atom with a non-zero offset is
  an internal error unless the carrier already went through range_count), or a second helper range_base(atom,
  site) for direct readers. The experiment below is what shows whether any is left;
- the functions report 1 lists as NOT READ (entry_checks, exclusive_pair, cov_of, leaf_cover_read,
  closure_cover, the array-part functions, L26; the 90 functions section 7 relabelled): read each now and decide
  it in the table: "reads the base or bounds of a range atom: loud, case <name>" or "does not: because <one
  line>". A function you cannot decide gets the internal error;
- a quantifier's or a pure application's pointer argument that is an element address (L15 fq_base_formals,
  fq_slot_from): the internal error with its case (the silent miss report 1 found);
- the stale comment at struct_pointer_rows (report 1 section 4 item 10);
- the lowering bit annot_ for a `check`, declared and set, read by nothing yet.
The five conditions for the snapshot, RUN: (a) the local compile through the build lock and
scripts/format.sh --check on your files (selftest_cases43.inc is untracked: format it with the pinned
clang-format by hand, as your predecessor did); (b) the VIR self-test, 0 problems, its two counts; (c) the new
cases through scripts/run_tests.py --expect-passed <n> over a directory holding exactly them, where they are
lowering cases (rh cases are counted by the self-test itself: say which is which); (d) every older self-test
output byte-identical to the baseline's; (e) the mutation.

THE MARKER EXPERIMENT (settled with the advisor, question 516; it is outside the plan's budget table and is
logged so; its result goes to audit round C-b). On a COPY of the C0b tree (build/m4.5e2/il/m/src, as instance 1
made build/m4.5e2/il/x/src: never the worktree's src/), built as its own binary in a build directory of its own
(a separate cmake build directory under build/m4.5e2/il/m/, or the selftest's translation units compiled and
linked by hand from compile_commands.json; it must not disturb build/cmake, which edg-backend uses):
  1. Builder::range_atom gives EVERY range atom it makes the constant offset 7777 when none is given (the marker);
  2. the NEW check.cpp refusals of C0a that would stop such a program are switched off (the offset operand's own
     rules, the marker-beside-offset rule; leave every older rule as it is);
  3. run the VIR self-test binary of the copy so that it lowers the WHOLE corpus (3,742 lowering cases) without
     Silicon, locally (it only writes .vpr files; no test run, no box).
  Result at C0: the list of every case that holds a range atom and lowers with NO internal error. Each is a path
  from a range atom to emitted text with no loud site on it. For each, name the function that produced the text
  from the atom (grep the emitted text for `offset_of(<the range's formal>)` and for the count) and either add
  its loud site to C0b (and re-run the experiment) or say why the path cannot carry an offset. Save the list as
  build/m4.5e2/il/marker-c0.txt with the copy's diff against the tree (build/m4.5e2/il/marker.patch), so that
  the instance after C3 can rerun it: at C3 the same experiment's emitted text is scanned for any bound that
  holds `offset_of(<range formal>)` without the marker.
  If the experiment cannot be built in the time you have, say exactly how far it got; do not replace it by a
  grep.

Hand back after C0b's snapshot and the experiment's C0 result. Report 3
(build/m4.5e2/il-analyst-report-3.md): the snapshot rows with the five conditions' outputs; the cases by name;
the completed consumer table (every row decided; the base-only readers marked); the experiment's list and what
you did about each entry; your token count. State file exact for a fresh instance (C1 is next).
