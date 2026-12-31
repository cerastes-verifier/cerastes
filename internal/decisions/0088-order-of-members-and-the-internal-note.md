# 0088 — The order of two members, and an internal check that fails beside the user's own error (M4.8)

- **Status:** **filed** (2026-12-30, M4.8 session 1, before any code: invariant 6), written from §6 of the plan
  `.claude/plans/m4-8-c-parity-close-out.md`, approved by the owner on 2026-12-29 (questions 1709, 1710, 2201), after the
  tables T-P and T-0 of Step 0 and the advisor's read (Fable; "proceed after the changes", all entered):
  `internal/pending/m4.8/s1/` (`t-p-table.md`, `t0-table.md`, `advisor-report-1.md`). Settled without the owner, for his
  review: 2340 to 2342 before the code, 2344 and 2345 after Audit P (`internal/questions.md`). **Accepted as built, both items** (2026-12-30; "As built" below).
- **Amends.** Item 1: records 0028 items 3 and 16 ("Completeness costs"), 0065 items 5 and 7 (the bullets "An ordering
  comparison in an annotation is a statement" and "'One object' in an ordering or a difference is one BLOCK"), 0037 item 12 (why a
  negated ordering in the `ensures` of a function without a body only weakens rests on 1a now). Item 2:
  record 0011 items 8, 9 and 11. No `inhale`, no axiom, no trusted row, no new category.

## Context

**Ordering.** Each member of a structure is a block of its own in the model (0028 item 16), so until now `&s.x < &s.y`
was reported in code, although C defines it (C17 6.5.8p5: a member declared later compares greater; CH2O, Def. 6.3.1:
`<` is defined exactly when both addresses lie in one object identifier, the whole variable or allocation, and compares
by offset in it), and in an annotation it was *false*, so that `check(!(&s.x < &s.y))` verified: an annotation that C
contradicts. The owner chose C's reading (1710 (a)) in the form 2201 (a): C's order where it is checked, today's meaning
where a contract or an invariant states an ordering, because two documented idioms lean on that meaning:
`p <= q && q - p == k` (the difference needs one array), and a string result's `s <= r && r <= s + cerastes_strlen(s)`
(the checker's trust in the result's string, record 0078 item 12, needs one array).

**Internal rows.** A row of category `internal` holds in every correct program (0011 item 11), so its failure ends the
run with status 3 and the words "cerastes bug". Silicon goes on after a failed assertion with its condition assumed, and
a contract that the user got wrong can break a row that leans on it. Then the run shows the right error on standard
output and "cerastes bug" beside it, and the user is told that nothing was said about the program.

## Decision

**1. The order of two pointers.** Write `B(p)` for `block_of(p)`, and `one_object*(p, q)` for "both non-null and
`lvloc(B(p)) == lvloc(B(q))`": both point into one *complete* object (a variable, a parameter, a heap block, with all
that lies in it). `lvloc` of a member's block is its parent's (`member_lv`), and of a root block its own cell
(`loc(b, -2)`), so two roots never agree.

- **1a. C's order, `C(p < q)`:** `one_object*(p, q)`, and
  - *one block:* the offsets compare (as today);
  - *siblings,* two blocks with one `parent_of`, and not at the edge: `index_of` compares, strictly for all four
    operators (`<` for `<` and `<=`, `>` for `>` and `>=`). `index_of(member(s, k))` is `k`, the position of the member's
    declaration. *At the edge* means: the member with the lower index is one past its end (`offset_of == len`) and the
    other is at offset 0. There the two addresses may be equal or not (padding), so the case is undecided;
  - *otherwise* (the edge; a nested structure against a member outside it; elements of an array of structures; two rows
    of a matrix): `rank(p)` and `rank(q)` compare with the operator as it is written, `rank(r: Ref): Int` an uninterpreted function of the prelude's
    `Block` domain with **no axiom**. So neither `p < q` nor its negation can be proved, and code that branches on it must
    be right for both answers.
  `rank` stands in a program's Viper only where one of its orderings is written with C's order.
- **1b. In code:** the liveness rows as before (0065 item 5); the row `pointer-comparison` asks `one_object*` in the place
  of one block; the value is the last three cases of 1a. Two pointers into different complete objects stay reported. 
  *The reference is the order of addresses inside one complete object:* CH2O's Def. 6.3.1, and C++ [expr.rel]/4, which orders
  such a pair or leaves the answer unspecified and never makes it undefined. ISO C's words (C17 6.5.8p5) name fewer pairs:
  members of one structure, elements of one array, one past the end only of the same array. For a pointer one past a member
  against another member, and (if "members of the same aggregate" is read without recursion) for nested members, elements of an
  array of structures and rows, cerastes accepts in code a comparison that the letter of C leaves undefined, and proves the code
  for both answers, or off the edge for the one answer every layout gives. Reporting those pairs is the fail-closed alternative,
  not taken (2201 (a), the plan's Part P; question 2340).
- **1c. Which meaning where.** *Today's meaning,* `S(p < q)`, "both non-null, in one block, and the offsets compare",
  holds in a clause of a contract (`requires`, `ensures`; of a function, a lemma, a function-pointer type) and in a loop
  invariant for an ordering when **every step from the clause down to it is `&&`, `||` or an arm of `?:`**, the encoder's
  nodes that keep a truth value looked through (`ReportAt`, `ToBool`, `BoolToInt`). (There is no implication operator: `!a || b`
  is a negation left of `||`, so `a` has C's order and `b` today's meaning.) In a loop's `keeps` clause the condition has C's
  order and the kept statement today's meaning (every accepted `keeps` that orders pointers compares the walking pointer with itself or
  with null, where the two agree: probes and a reading of the refusals, not a proof; their pair is held out of `tests/`, because the
  Viper lint has never known an ordering in a kept walk: `internal/pending/m4.8/s1/keeps-held/`, `s9.md`). *C's order* holds for every other ordering in
  an annotation: under a negation, in the condition of a `?:`, as an operand of `==`,
  `!=` or arithmetic, as an argument; in a `check`, a ghost statement and a statement of a lemma's body. In the body of a
  `pure` function and in a function that a quantifier names an ordering of pointers stays refused (0065 item 1, M8); a
  session that lifts it gives it C's order (2201). It stays refused too in a `decreases`, under `cerastes_old`, in an atom's
  count, in an index and in a predicate (whose value clauses compare integers and sequences only).
- **1d. One node, one meaning.** A clause is assumed on one side of a call or a loop's edge and proved on the other, so a
  given ordering must be read alike at every place that lowers it. One pass over all clauses of the program classifies
  every ordering **before** any lowering, by its node. An ordering that is lowered in a contract or an invariant (that of a
  `do … while (0)` included, which is lowered as code is) and is not classified is an internal error (status 3), never a
  default; so is a node met with two meanings. Read at this commit: no lowering copies an ordering's node (the places that
  rebuild clause expressions copy a quantifier's arguments, a `&&` spine or a place, where no ordering can stand).
- **1e. Two complete objects, in an annotation:** as before: the statement is false and its negation holds
  (`check(!(p < q))` over two unrelated local variables verifies; the page says so), where the function can tell the two
  objects apart. Where it cannot, the negation is not provable: two pointers into two blocks of one complete object (the change that
  2201 asks for); and, as before this record, two parameters with an `owns` each, and a local's address against a
  global that the function holds no permission to. *One such pair was provable before:* a parameter against the first element of a
  global or `static` array (`check(!(p < ga))`), because the one-block order needs `offset_of(p) < 0` there; now `p` may lie in another member
  of the object that holds `ga`, so it is reported (Audit P, S1; `m8.md`). So is a member of a freed block against a member of a new one.
  With two null pointers `check(!(p <= q))` verifies, although C++ makes `p <= q` true there (older; M8).
- **Why it is sound.** `S` implies `C` for each operator, in every state. *One reading satisfies every axiom and every emitted
  fact:* `lvloc(b)` is the liveness cell of the complete object that holds `b`; `parent_of` and `index_of` of a root stand in no axiom
  and no emitted fact, so the reading gives each root a parent that is no structure's slot, and a root against a member falls to
  `rank`; `rank(r)` is the address `r` had while its object lived. In it each case of 1a is the order of the addresses, so what is
  proved for every `rank` holds for the real one, and a branch that the code takes is a branch the proof covers. *The sibling case has
  three premises:* the order of declaration is the order of addresses (unions, bit-fields, base classes, non-public and
  anonymous members and `packed` are refused), no member has size 0 (below), and every offset lies in `[0, len]`. No fact is assumed that is not proved
  elsewhere: `C` stands in obligations, in a clause's own meaning (one for both sides, 1d) and in the value of an
  expression. `parent_of` of a root block is unconstrained, so it is read only under `lvloc` equality **and** blocks that
  differ. The trust in string results (record 0078 item 12) reads only orderings that 1c gives `S`:
  `check.cpp`'s `string_ordered` and `result_string_chain` and the encoder's `read_chain` take conjuncts of an `ensures`
  clause's `&&` spine, or of the right side of `r == NULL || …`, and `cerastes_strlen(r)` means something only through that atom.
  The walk over contracts without a body (0037 item 12) accepts or refuses and gives no fact.
  *Equal addresses:* the strict comparison of siblings needs that no member has size 0. Every such form is refused in both
  modes (`struct E {}`, `int a[0]`, a flexible array member, a structure of only such: 0043 item 2, 0059 item 2, 0063 item 1); a
  session that lifts one sends its pairs to `rank`.
- **What a user may notice.** `!(p < q)` over two blocks of one object no longer verifies in a `check` or an invariant or at a call
  of a function that requires it; in a position of C's order a positive ordering no longer says "one array"; `p <= q || !(p <= q)`
  is no tautology (its two halves have two meanings). A negated ordering in the `ensures` of a function *without a body* now tells its caller more (`!C`
  implies `!S`, not the other way): a trusted contract that is false can make its caller's proof vacuous where it did not
  before. The same holds of every trusted contract. An `ensures(result == (p < q))` no longer says that the two point into one
  array, so `q - p` behind it asks for that by a clause of its own.
- **Objects that have ended** (Audit P; question 2344). A `check` (or another position of C's order) that orders two members of a freed or out-of-scope structure verifies now, as one over
  two elements of a freed array did before. It states the order of the addresses that the two had, which is true, and it says nothing
  about a use: code that compares them is reported (`lifetime`) as before.
- **What stays refused or undecided:** the pair `&s.x + 1`, `&s.z` with `y` declared between them (the edge test looks at the two
  offsets and not at the distance; fail closed); `&gs.x < &gs.y` on a global written directly (the front end folds it: 0065 item 7,
  question 478), and two constant offsets written into one array (`&ps[0].x < &ps[1].x`); an ordering in a measure, in a contract of a `pure` function; the depth cases of 1a (M8 if a user asks);
  `q - p` between two members (undefined in C, reported as before).

**2. An internal row that fails beside the user's own error.**
- **2a. The rule.** After a run whose output is a verdict (0011 item 11), a failed row of category `internal` is
  *explained* when it stands in the Viper method of a C function in which the same run reports at least one user error. The
  function of a row is the method whose head is the nearest declaration head above the row's line in the `.vpr`
  (`f_<name>__<id>`, or its contract's method `f_<name>__<id>__wf`: one C function); a row under any other head (a
  Viper `function`, a predicate, `program_start`, a dispatcher of function pointers) has none and is never explained. The test is
  made for each error Silicon reports, before equal texts are merged; the function of a user error is that of its own row in the
  `.vpr`, not of its C line; a head counts when its whole name is `f_<name>__<digits>` with or without `__wf`, and the row stands at
  or below it.
  When **every** failure of the run is an explained internal row, the run prints the errors as always and then, once
  each, sorted, on standard output

  `<file>:<line>: note: an internal check of cerastes failed as well: <message> (mend the errors of this function first; a note that stays without them is a bug in cerastes)`

  and ends with status 1. In every other case nothing changes: status 3, all failures on standard error.
- **2b. What it never does.** It never gives status 0 (that needs a run without an error and without a failure). It does not
  cover a time-out, an unmapped line, an unknown error, two rows on one line, a user row that fails for another reason
  than its own, or output that is not a verdict. It is off when a self-test hook is active (0011 item 13). (The hooks
  `library_fixture`, `vlibc_source_fixture`, `system_fixture` and `include_evidence` are not handed to the pipeline, today as before:
  the rule stays on under them.)
- **2c. The harness.** A test in which the note is printed fails unless its header lists it, by line and by its message:
  `// expect: internal-note <message> @ L<n>`, the row's whole message, allowed only beside `expect: error` lines, never in a `.vpr` test; one header line
  for one note; a listed note that is not printed fails too, and so do a note with status 0, a note on standard error, an error
  behind a note, notes out of order or printed twice, and a line that begins like the note and does not have its whole form. The
  message is asked for because one internal row could otherwise take another's place on the same line unseen. *An `internal-note` line is an expectation
  (invariant 1):* it is written only in the test of an entry that a record names (2e's today), never to make an existing test
  pass; `run_tests.py --check-headers` holds the list of the files that carry one and fails on any other. *The text cannot drift
  unseen:* the driver's self-test prints one note rendered by the driver's own function, and the harness's self-test requires that
  line among the internal notes. *Every reader of the driver's status reads the note too:* `mutate.py` counts a mutant whose run ends
  with status 1 and a note as a tool failure, as status 3 was before this record (a mutant has a user error by construction, so an
  internal row that it breaks would otherwise become a kill); its self-test is a fake driver that prints an error and a note with
  status 1. `viper_mutate.py` counts a listed note's row as expected in the base run and never as a row to mutate. A session's tool
  that sorts runs by status (a differential's runner, a table, an auditor's probe) gives a run with a note a class of its own. Reason: 6,085 must-fail C and C++ tests ended with status 3, and so failed, when an encoder defect showed as an
  internal row beside the expected error; without this line they would pass. An encoder defect is then seen exactly as
  before by every test that does not list a note.
- **2d. What the user loses:** a run with a user error AND an independent defect of cerastes in the same function says "1"
  now, with the note; the defect comes back as status 3 when the error is mended.
- **2e. What it covers** (table T-0, `internal/pending/m4.8/s1/t0-table.md`: each program once on the base in both modes, the two modes
  alike). *Status 1 with a note from now on:* E10 (a write through a `reads` element beside a second range, in a loop), E11
  (an `ensures` atom under another guard than its `requires` partner's), E12 (a pass-through without its tie; S19's entry: its two `permission` errors are the known cost of a lent share, whose way out, the
  tie, is on the Memory page), E13
  (`return &p[3].x;` past the range, and its kin), E14's second form, E23 and E24 (a quantified `ensures` that no atom
  holds; an unheld `*n` in a `requires`). In E11, E23 and E24 the error stands in `__wf` and the internal row in the body, or the
  other way round: hence "one C function", not "one Viper method". *Still status 3, and M8's:* **E8** (a permission atom read
  through a block site's cell: the row that fails is a USER row, for a missing permission and not for a false assertion, and in
  one form no error is printed at all), and **E14's first form** (the internal rows stand in the synthetic method of a call through
  a function pointer, `fnptr_call_3`, the user error in the contract type's `fnptr_ext_3__wf`).
- **2f. The message of an internal row can read like a user's** ("returns without owning `*b`, which its contract promises"). The
  note's fixed beginning says whose check it is; the message stands behind it unchanged.

## Tests, facts relied on

**Measured before the record** (`internal/pending/m4.8/s1/`): *T-P* (`t-p-table.md`): 117 statements on a prototype of
item 1, C23 and C++20 alike: no wrong statement verifies, neither side of an undecided pair does. Over the 1,506 tests whose Viper
holds an ordering or a `pointer-comparison` row, 26 tests change their Viper, 2 their outcome (the two flips); the text rule that
gives all 26 back to the base is the inverse tool's (`unorder.py`); 520 s before, 512 s after over their 52 runs. *T-0*
(`t0-table.md`): item 2e.

**Existing Viper that changes:** programs that order two pointers in code or in a position of C's order: the row and the value
of 1a and 1b, and the line `function rank(r: Ref): Int`; nothing else. Item 2 changes no Viper and no map.

Tests of item 1: members in code, in a `check`, negated, at one past the end, nested (neither `check`
verifies), under `||` and in a `?:` condition; a caller that passes two members to `requires(p <= q)` (reported);
`check(!(p < q))` over two unrelated objects (verifies); the fifteen programs of CH2O's chapter 2 and section 6.3 where
cerastes decides. Flips (2201): `ptr_spec_order_members_wrong.c` becomes a verified test with a new wrong twin;
`ptr_arith_order_two_objects.c` loses its line for L28. Tests of item 2: one for each covered entry, a program with an
internal failure in a function without a user error (status 3; by the driver's self-test, no C program reaches it on
purpose), a must-fail test with an unlisted note (the harness's self-test).

**As built** (M4.8 session 1, 2026-12-30; base `6a648313a2`)
- *Item 2* is Commit 2 (`692dcdc525`). `src/driver/report.cpp` finds a row's function by the nearest head above it in the `.vpr`; 2,321 self-test checks. Audit N (Opus): nothing blocking; its rule
  agreed with an independent oracle on 235,406 pairs of rows; two cases more in the driver's self-test, and `rejections.py` reads the note. Nine must-fail tests list a note, each with a verified
  partner. Not covered, with programs: 2e (E8, and E14's first form), `m8.md`.
- *Item 1* is Commit 1 (`efde8c268a`), in seven files: `lower.cpp`, `prelude.cpp` and the self-test as the plan says, and `lowered.h`, `lowered.cpp`, `emit.cpp`, `prelude.h` for the flag that declares `rank` only where it is used.
  Audit P (Fable): no wrong program verifies through it; its blocking finding was on the evidence: the inverse tool gave back, and the lint's draft let pass, a complete-object test beside the plain comparison of
  offsets (two members compared by their offsets in two blocks). The tool never emits it; both now refuse it.
- *Proof.* 19,893 programs regenerated: 19,841 identical, 52 (26 tests, two modes) given back by `internal/pending/m4.8/tools/unorder.py`, none failed; 7,516 refusal runs alike in tag, line and text; of the
  self-test's files 6,199 identical, 17 given back, 14 new. The only expectations that changed are 2201's two.
- *Time.* A function that calls one with two pointer parameters costs the same as before (`internal/notes/m4.8.md`, "From M4.8 session 1").
- *The lint* is Commit 1L. A complete-object test stands only before C's order of the same two operands, the plain comparison of offsets only behind the one-block test; `rank` stands in method lines alone (a contract's
  too), never in an axiom, a predicate or a prelude function; each ordering in code has its row under the same guard, with its sign (a row falls when a
  name in it or in its guard is assigned). Audit L (Opus, 7,066 mutants): no text with Audit P's shape passes both the lint and the inverse tool.
  *After the join (2026-12-31):* the rule reads S21's guarded leak rows too (`assert forperm t: Ref [t.tok] :: (!(..) && ..) && ..`, record 0087 item 7): under their `!` a comparison of two offsets is let through as the membership test of a framed read (a held range, a held local array) whose `?:` reads the same cell; a contract's ordering in the spelling that the lowering writes is refused there. *What it does not see* (Audit L): one wrong guard written alike at all places of a loop, and a negation without a `!`.
  *What the lint does not see:* a row whose guard reads memory still counts after a store to that place (`s.f && a < b; s.f = 1; s.f && a < b` with the second row lost; `s9.md`). *What neither sees:* one meaning written for the other (1c) where the text is otherwise right. The lint refuses today's meaning under a `!`, but not on the left of `==>`, where the lowering itself writes it for the right side of
  a clause's `||`; 1c rests on its tests and on Audit P's probes.
