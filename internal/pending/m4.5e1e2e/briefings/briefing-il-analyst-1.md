[Read build/m4.5e1e2e/briefings/common.txt first: it is the first part of this briefing.]

Your role is il-analyst, the first instance of this session, for the VIR and lowering half of THREE DIMENSIONS.
Yours: src/vir/** (vir.h, vir.cpp, check.cpp, lower.cpp, lowered.*), src/viper/** and the session's self-test
cases, in a NEW file src/viper/selftest_cases38.inc (one #include and one define_* call per group in
selftest.cpp, as selftest_cases37.inc has them). Never yours: src/backend, tests/, scripts/. You are the only
holder of the src/vir and src/viper files. Your lane is ~/cerastes-e1e2/il. State file:
build/m4.5e1e2e/il-analyst-state.md.

Read, in this order:
1. record 0064: the terms at the head of "Decision", items 2, 3, 4, 5, 6 and 13 in full. Item 13's bullet
   "Three dimensions" (written today, before your code) is the rule text of this task: the two shapes, the
   layout, the trusted allocation's name and clauses, the rows, the order of slices, what is carried over
   and what is not built. Where the code you find cannot do what that bullet says, or the bullet does not say
   what a site must do, ASK: do not choose.
2. internal/pending/m4.5e1e2d/recovered/il-analyst-report-7.md, the section "What 4a, 4b and 4c do now": 4c
   is your predecessor's note on where this work starts (which walkers read one inner level: ElemLeaf::count,
   row_leaf/is_row, RowOuter and the two index words of elem_addr, row_array_alloc_method's two binders,
   check.cpp's local_matrix_type and automatic_array_reason; which refusal cases exist for depth 3).
3. internal/pending/m4.5e1e2d/recovered/il-analyst-report-10.md: the table of sites that can raise the
   "row of a matrix" internal errors, and why a row cannot reach each. Three dimensions puts a MATRIX where
   a row was: every line of that table is a site you re-argue or guard.
4. internal/pending/m4.5e1e2d/recovered/auditor-report-S5-handback.md, finding 1 (the text pin of
   split_candidates' candidate) and the note on the missing C-level twin.
5. internal/handoff.md section 3, the block "From the third session of M4.5e1e2's continuation" (how Part E
   was built; the family of internal errors to probe for).
6. the plan's section 3 (rules 1 and 5) and section 13 ("Part E").

THE METHOD (the one that worked for two dimensions; the plan's "one build, one proof" did not):
- Work in PROVED SUB-STEPS of 15 to 45 minutes. Each sub-step ends in a snapshot ref
  (refs/tmp/e1e2e-il<N>, made with a temporary index and git commit-tree; never a branch commit) for which
  ALL of this holds, and your state file gets one table line per snapshot saying so:
  (a) the Mac compiles it (lockf build/m4.5e1e2e/build.lock cmake --build build/cmake) and
      scripts/format.sh --check is clean;
  (b) in your lane: cerastes-vir-selftest writes every case with 0 problems;
  (c) the sub-step's new or changed cases pass through Silicon by scripts/run_tests.py --expect-passed <n>
      over a directory that holds exactly those cases (the harness counts errors: a sweep of your own that
      compares error lines is not this run);
  (d) EVERY OLDER self-test output is byte-identical to the base's (take the base's output in your lane
      before your first edit; a case you re-point or remove is listed by name with the reason);
  (e) one mutation check: break the new row or fact on purpose and show a case fails.
- No existing program's Viper may change. A function you touch writes the same text as before for every
  type of depth 1 and 2. edg-backend's end-to-end vprdiff will show it at each joined proof; your (d) is the
  early form of it.
- Every walk of an array's or a structure's leaves either handles the three-index path or stops with an
  internal error on a path it does not handle. A matrix must never be read as a row, a row never as a cell.
  When you give a walker the third level, your report says so per site; a site you leave reading one inner
  level gets a guard that fails loudly, and a refusal in check.cpp in front of it.
- check.cpp refuses whatever a slice has not built, BEFORE lowering can see it. The encoder's gate
  (kOpenDepth3 in src/backend/encode.cpp, edg-backend's file) stays closed until a joined proof; you prove
  your slices with hand-built VIR cases, which need no encoder.
- Every obligation is an explicit row in source terms before the access it guards (record 0028 item 11).
  The emitted Viper holds no inhale, assume or axiom that is not already there with its tag.

THE SLICES, in the record's order. Stop and report at the end of each (a report per slice: the orchestrator
cuts an interim joined proof and an audit round from your snapshot, and you go on with the next slice
meanwhile unless told otherwise):
  Slice 0 (short): auditor S5's finding 1. The self-test cases e1e2e_split_*_local_pick_* pin
          split_candidates' candidate for a matrix member by a text that cannot tell the matrix's first cell
          from the first row's slot: make each pin name its form with its own member index, and show by a
          mutation (the candidate changed to the row's slot) that a case now fails.
  Slice 1: automatic locals of both shapes in code (record: "(1)"): T c[N][R][C] and struct W v[N] with a
          matrix member; reads, writes, the three bound rows, initial values with the zero fill, &c[i][j][l],
          a row c[i][j] as a pointer and passed to a range callee, a matrix c[i] passed whole to a row
          parameter, loops (the places per leaf, nested loops), sequencing keys, the scope exit; the trusted
          alloc_arr_mat_<t>_<R>_<C> and zero_arr_mat_<t>_<R>_<C>.
  Slice 2: a row parameter whose row is a matrix, with ranges over matrices, the contract read a[e][e2][e3],
          calls, returns, the tie of question 367; a range over structures with a matrix member and the
          contract read p[e].m[e2][e3].
  Slice 3: globals and static locals of both shapes (program_start's row groups, owns(g), reads(g)).
  Slice 4: members (struct K { T c[N][R][C]; } and a member array of structures with a matrix member).
In every slice, probe question 392's family with cases of your own: the array as the FIRST member; two atoms
of each kind over two pointers; a call with two reads atoms; an unatomed pointer to the cell's type beside the
object; a pointer member in the structure. An exit 3 you find is fixed in its slice or reported with the case.

BEFORE YOUR FIRST EDIT, send report 1 (Write tool, build/m4.5e1e2e/il-analyst-report-1.md), from reading
only, in at most 45 minutes: (i) the list of sub-steps you will take for slices 0 and 1, each with the
functions it touches and its cases; (ii) every place where the record's "Three dimensions" bullet and the code
disagree or where the bullet is silent on something a site must decide (each as a question: fail-closed or
unsound first, the facts, what you would do); (iii) the exact Viper text you propose for
alloc_arr_mat_<t>_<R>_<C> and zero_arr_mat_<t>_<R>_<C>, beside alloc_arr_row_<t>_<M>'s as it is emitted today
(the test-mutator writes the lint's rule from the real text after your first snapshot, and the auditor reads
the trusted contract: it must be satisfiable, give each (receiver, field) pair once, and say nothing that is
not true of C). Then start slice 0 and slice 1's first sub-step WITHOUT waiting, on everything report 1's
questions do not block.

Your context is the limit of your work: lower.cpp is about 27,000 lines. When you have used about 500k tokens,
or at the end of a slice if you are past 350k, bring your state file up to date (the snapshot table, the files
you hold, the exact next sub-step, what you learned that the next instance must not rediscover), say so in
your report, and stop: a fresh instance continues from that file.

Each report: the snapshot to join and its table line; the functions you changed; per site, what it does now;
the guards you lifted and the ones you kept; the cases, their count and times; the mutation you made; what you
left as a listed limit; anything that did not run.
