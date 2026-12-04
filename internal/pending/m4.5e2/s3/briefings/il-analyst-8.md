[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": the box is down and your runs are local, at most 8 jobs, one run_tests.py runner at a time.]

Your role is il-analyst, instance 8. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc). Never yours: src/backend, tests/, scripts/. You are
the only holder of your files.

You continue from build/m4.5e2/il-analyst-state.md; read it first (last proved snapshots: e2-il57 = C3 Step B1
proved in Silicon locally; e2-il58 = the element read `*(p ± i)` in a contract; next free name e2-il59), then
build/m4.5e2/auditor-report-C-a-revised.md: its section 4 ("Findings", with the probe sources inlined) and
section 5 (question 522) and 6.3 (the five-function probe). The probe sources are in build/m4.5e2/audit-C-a/.
Read record 0065 item 7 IN FULL as re-amended (the record's last commit is 37fc322e): the bullets "Its
`overflow` row", "One object ... is one BLOCK", "Across qualifiers", "The value form over a pointer to
structures", and item 8's bullet on a range over rows at an offset.

YOUR TASK IS AUDIT ROUND C-a's FIXES in the lowering and the checker, each with its cases, in proved snapshots
(five conditions RUN locally; (d) against the local output of e2-il58, which chains to e2-il53; any older case
whose text changes is named):

F-528 (finding 7; record item 7, "Its `overflow` row"). In an ANNOTATION (a requires, an ensures, a loop
  invariant, a check: annotation()), the `overflow` row of a pointer difference is NOT written where the
  PtrDiff node is itself the operand of a comparison (==, !=, <, <=, >, >=) whose other operand has a SIGNED
  integer type of the difference's type or wider; no conversion on the difference is peeled (if C converted the
  difference, the node under the comparison is the conversion, and the row stays). Everywhere else the row
  stays as it is today, a user row. In CODE nothing changes. If deciding "direct operand" needs more than the
  comparison arm of binary() and a flag passed to ptr_diff, STOP and report: the fallback is to keep the row
  everywhere. Cases e2cf_diff_*: `p <= q && q - p == k` under live atoms verifies (int k and long k: say what
  type the comparison's other operand has after C's conversions and whether an `int` k is "wider or the same":
  the usual arithmetic conversions make it long, so the node is a conversion on k, not on the difference);
  `(q - p) + 1 == k` reports ONE `overflow` at the contract; and the auditor's five functions f, g, h, k, m of
  its section 6.3 as cases: every one a USER row (overflow or conversion) or verified, NONE an internal error
  (the pure application's parameter-range row must keep its premise: the difference as an argument keeps its
  overflow row). Mutation: the exemption widened to any parent (the application case must then show an
  internal error or a wrong verdict).
F-5 (finding 5). The invariant of a `do { } while (0)` loop (do_once) is an annotation: annot_ is set while it
  is lowered, so an ordering there is the statement and the value forms draw the invariant's rows. Cases from
  the auditor's d01_once_inv.c (once_order verifies its invariant; the code comparison after it still reports).
F-4 (finding 4, the checker's side; edg-backend has done the encoder's). `&p[e]` AS A VALUE (a Subscript-form
  ElemAddr that is not the place of a read) is refused by check.cpp wherever `p ± i` is refused by
  new_form_rules: inside a contract's index, count, an atom's offset and a quantifier's trailing argument, in a
  `pure` function's body and own contract, in a measure and a function's decreases. `p[e]` as a READ is
  untouched everywhere (the positive cases for it must still pass). Rejection cases for each position.
F-6 (finding 6; record item 7's last bullet). The value form over a pointer to STRUCTURES in a requires, an
  ensures and a loop invariant (`r == p + i`, `q == p + i`, `p <= r && r < p + n`, `&p[e]` as a value, over
  `struct S *p`): record 0064's rule in check.cpp ("the element of a pointer to a structure in a contract other
  than the read of one of its members") is lifted for the VALUE form only. Build it if the lift is that rule
  alone and the lowering's term needs nothing new (cases from the auditor's s01, s02, s03b: a positive and a
  bound-row twin in a contract and in an invariant). If it needs more, leave it refused with a text that NAMES
  the construct ("pointer arithmetic over a pointer to a structure in a contract ...: M8, record 0065 item 7")
  and say exactly what more it would need. Also say what `(p + i)->x` in a contract does today (your
  predecessor re-pointed two cases to it as "still refused"): record item 3 makes `(p + i)->x` the member read
  `p[i].x`, which record 0064 accepts in a contract; build it only if it is the same element-member path with
  the form carried (as `*(p + i)` now is), otherwise report.
F-525. check.cpp refuses a range atom over rows (a row-pointer parameter) at an offset, with a rejection case;
  the lowering's internal error behind it stays.
F-texts ("Messages not in source terms"). (1) check.cpp's literals that still name "M4.5e2" for forms that are
  not built by it (the auditor saw "(record 0062 item 4: M4.5e2)" surface): re-point each to the home record
  0065 item 1 and plan.md give it (M8 for a base, an index form or a quantifier form outside items 7 to 10;
  M4.5f1 for a pure body; "Part D" only for a measure and for atoms in an invariant); list every literal you
  changed with its old and new text; a text that an existing test's printed output shows may change only in
  its home words. (2) the quantifier over `p + 1` that reports first at the `pure` function's line: leave it
  (C4 builds the form) and say so.
ONE PARAGRAPH FOR THE OWNER'S QUESTION (finding 2; no code): what it would cost to leave an ordering in an
  annotation UNDECIDED when its operands point into two different blocks of one enclosing object (two members
  of one structure, two rows of a matrix): how "same enclosing object, different blocks" can be said in the
  model (parent_of, member, block_of chains), what ptr_order_statement would become, what it does to triggers
  and to Silicon, and what could go wrong. Write it in your report; build nothing.

Order: F-528, F-5, F-4, F-525 first (snapshot e2-il59), then F-6 and F-texts (e2-il60). Hand back at a proved
snapshot when your context passes about 35 minutes, state file exact. NOT yours in this instance: callers of a
function with an offset range, loops, markers, pure framers, the quantifier's offset argument (C3 B2, B3, C4).
Report 8 (build/m4.5e2/il-analyst-report-8.md): each fix with its cases and the five conditions' outputs; every
older case re-pointed or removed by name; every run listed as local (fallback) with its command; the paragraph;
questions (fail closed or unsound first); your token count.
