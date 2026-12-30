# 0067 — The Viper lint: trust-point rules stay a gate; row rules freeze behind a Silicon mutation check

- **Status:** accepted (owner, 2026-12-04: "Follow your recommendation", decision 3 of the re-plan of 2026-12-04,
  `.claude/plans/m4-replan-2-efficiency.md`). **The freeze is conditional on spike S55 (item 4).** Amends decision
  0012 item 11 (the lint) and the lint items that extended it: 0043 item 13, 0059 item 12, 0060 item 16, 0061 item 11,
  0062 item 12, 0063 item 15, 0064 item 17. Reverses the owner's answers 407 (a fourth agent holds the lint), 408 and 409
  (S9: tighten the lint) for what follows the spike. Invariant 4 is unchanged.
- **Session 4 (2026-12-04):** spike S55 adopted (item 8); the mutation check built (items 2, 9, 10, 16); the freeze
  built and PARKED, not in effect (item 14); the lint's gates of item 15 committed.
- **Milestone:** the re-plan of 2026-12-04; built in M4.5e2 session 4.

## Context

`scripts/lint_viper.py` reads the Viper that `cerastes verify` emits for the test suite and the VIR self-test, and
`check.sh` fails on its refusals. It never runs inside `cerastes verify`: a user's program does not pass through it.
It began (M3, 569 lines) as invariant 4's check of the places where Viper text becomes unsound by assumption: untagged
`inhale`/`assume`, axioms, domains, bodyless methods, `decreases *`. It is an allow-list, so every encoding that put a
new shape into the Viper (ranges in 0060, quantifiers in 0061, structures, arrays of structures, offsets in 0065) had
to be admitted by a new rule. It is now 12,137 lines with 19,081 lines of tests and 7 MB of fixtures; the encoder
writes a type-witness comment only so that the lint can read structure tables (0064 item 17, Part W: one session).

What the session record shows (the post-mortem of 2026-12-04, method: status, handoff, every record, the pending
reports and the lint's commit log searched for the lint finding or refusing something, each hit read):
- The lint's own real catches are in the trust-point family: question 279 (two facts `f__wf` could not assume
  safely; left out, fail closed). Audits also found the lint too permissive more than once (0061 item 11's unguarded
  keep fact; `d507551c`; 0064's "a lint relaxation that hid an obligation").
- Every refusal of real emitted text found in the row rules was a false alarm on a correct program that verifies,
  with its wrong twin failing: questions 357, 375, 390, 442, 532, 540, 0063's R4; one audit counted 288 such problems
  over 329 files. In M4.5e2 session 3's mutation table (62 mutants of the offset's readers) Silicon caught 39 and the
  lint none.
- The row rules narrow the language: question 480 rejects a correct structure copy at its C line because the lint
  refuses its Viper; tests hold one structure type per member key because a second declaration makes a clean file
  show 18 problems (0064 item 17). They also pin the encoder's binder names, an obstacle to refactoring the lowering.
- Cost in M4.5e2 session 3: the lint lane was 8.0 of 33.6 agent-hours, and three reserved row rules blocked Part C's
  commit (question 532).

**What the row rules do give** (soundness first): a backstop for a row that the encoder drops or weakens in a shape
that no must-fail twin exercises. Silicon cannot see a missing row either. Freezing them without a replacement would
open that gap, so the freeze comes with a check that closes it with Silicon as the oracle.

## Decision

1. **Two families.** Session 4 classifies every function of `lint_viper.py` that can append a problem (the `lint_*`
   passes and the `*_problem(s)` checks, listed and counted first) into one of them, and a
   soundness-auditor reads the classification before item 3 takes effect:
   - **G (gate, unchanged):** what Silicon assumes or cannot check by itself:
     - tags and trust points: `inhale`/`assume` with `// cerastes:inhale-ok <reason>`; bodyless methods with
       `// cerastes:trusted-contract`; the `Block` domain and its four axioms exactly, and no other domain or axiom
       but the tagged ghost domains of 0061/0062; no bodyless top-level function; no `new(...)`; `wildcard` only where
       admitted; termination (`decreases _`, `decreases *`, conditional measures); jumps (backward `goto`, labels with
       invariants, a `goto` into a block);
     - **quantifiers and facts in assumed positions:** the facts assumed in `f__wf` methods (keep facts, ties, type
       ranges, `hva_`/`hvq_` facts), the exact text of trusted methods and typed views (`alloc_*`, `zero_arr_*`,
       `copy_arr_*`, vlibc's views), `program_start`'s assumed facts, `pf_` function shapes;
     - ghost-state discipline: `Perm` formal and result bounds, `Perm` locals assigned only snapshots, the heap token
       and `forperm`, the uninitialized flags set only by the write, the owner ghosts;
     - the position map's format and completeness (invariant 7).
   - **R (rows, frozen):** the rules that re-derive which checked rows, guards, amounts and groups a construct must
     produce: quantified and range rows, loop conjuncts of array and range places, scope-exit completeness, global
     and member groups read against structure tables and the type witness, call and return rows (at offsets too),
     partner sums, kept-flag rows, the bound-local grammar.
   A rule that mixes both is split or stays G. A G rule is never weakened by this record.
2. **The Silicon mutation check** (`scripts/viper_mutate.py`, new, built in session 4 from `lint_mutate.py`'s
   generator): it takes the kept Viper of must-fail tests (tests with an `expect: error` line) and of the VIR
   self-test's failing cases, makes mutants that model a dropped or weakened row (a body `assert` row dropped, a
   `requires`/`ensures` row dropped, a conjunct dropped, a bound widened by one, an amount raised, a guard set to
   `true`), and runs Silicon on each. A mutant that still reports the test's expected error is caught. A mutant that
   verifies or loses an expected error is a **survivor**: a row no twin exercises. A survivor in a part's new tests is
   fixed before the part's commit (a twin added, or the row shown redundant in the part's status entry); survivors in
   the older corpus are listed for M4.8's mutation run.
   *Amended by M4.8 (session 1, 2026-12-30):* not every class weakens the row it changes. An overflow row is
   `!(a < MIN || MAX < a)`: moving that bound outwards makes the row *stronger*; so does `true` in the place of an assertion's
   guard, and an amount raised to `write`. A stronger copy of a row that fails often goes on failing (in a uniform sample of the
   whole corpus 41 of 65), and where it is noticed, that does not show that a weaker row would be. The class `bound-widened` is
   three classes by what it does to its row: `bound-widened` (weaker), `bound-strengthened`, `bound-moved` (not decided by reading);
   old result files keep their old name readable. `--owed` counts a group as covered only by a kill of a dropped or a weakened row:
   `guard-true`, `amount-raised`, `bound-strengthened` and `bound-moved` cover none, and their own groups are explained only by a
   kill of a dropped or weakened mutant of the same row shape. The freeze, walk and chain classes keep their kills: they model
   misplaced or repeated statements (records 0078, 0077 item 13, 0073 item 19). The key of a bound group holds the changed comparison
   (a kill of `0 <= k` does not cover `k < n` of the same row), and `--not-measured` lists each group whose mutants all ended at a limit as
   unexplained. **What the tool still does not make:** a *weakened*
   bound under `!` or a guard (`MAX < a - 1`, which would let `MAX + 1` through), so the run says nothing about an overflow row that
   is off by one (`s9.md`, "three gaps", (1); question 2343).
3. **The freeze (after item 4's spike says adopt):** the R rules keep running and print their findings as warnings;
   `lint_viper.py` exits non-zero on G findings only. Byte-identical regeneration against the base (the neutrality
   gate every session already runs) catches a change to an existing program's rows; the mutation check carries the
   new shapes. No new R rule is written; an R rule that refuses a correct program is not "fixed" by an admission.
   S9 is re-scoped to "retire the R rules the mutation check covers" and planned only if the owner asks for it.
4. **Spike S55, before the freeze** (session 4, the lint lane, beside Part C's landing). Thresholds fixed here,
   before it runs:
   - Input: Part C's 69 new must-fail test files (of its 137 new test files; counted in the worktree on 2026-12-04) and a
     sample of every 29th of the 2,945 older ones by sorted path (about 101). Capped at 2 hours; past the cap, the
     sampled branch.
   - Measure: mutants per test and class, Silicon CPU-seconds per mutant, survivors; the wall times below are
     projected as CPU-seconds divided by 16 (this workstation's threads), not read while other lanes run.
   - **Adopt** if the full mutation check over a part of Part C's size takes **at most 60 minutes** of wall time at
     `-j16`: it runs at each part's end on the part's new and changed twins, and once over the whole corpus at M4.8.
   - **Adopt with sampling** if it takes **60 to 180 minutes**: one mutant per class per test, same cadence.
   - **Do not freeze** if even the sampled check exceeds 180 minutes: the R rules stay a gate, the owner is asked,
     and Part D keeps the lint-owner lane.
   - The spike's survivors in Part C's tests are fixed before session 4 closes (twins), or listed with a reason.
5. **What Part D does on each branch:** adopt → Part D writes no lint rule; its new shapes show as R warnings,
   listed in its status entry, and its twins go through item 2. Do not freeze → Part D's lint work is as planned in
   `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`, Part D, with the lint-owner lane.
6. **Question 532's three patch pairs** (the owner's "Admit") are applied first, as the handoff says: they make the
   tree's check green before the freeze, and they are R rules unless the classification says otherwise.
7. **The ensemble:** after the freeze the lint is the test-mutator's again (three Sonnet agents, as before
   2026-12-01); the lint-owner lane ends with S55 and the classification.

**Amended after spike S55 and audit A3, before the freeze's code** (M4.5e2 session 4, 2026-12-04; settled with
the advisor; the lint-owner's reports and the table in `internal/pending/m4.5e2/s4/`: `s55.md`, `lint-classes.md`,
`auditor-report-A3.md`):
8. **S55 selected ADOPT.** The full check over a part of Part C's size projects to 54.6 minutes of wall time at
   `-j16` (CPU-seconds measured under a load of 8 to 19, divided by 16; 30 minutes calibrated on eight tests at a load
   of 3 to 8), with the tool's JVM options `-XX:TieredStopAtLevel=1 -XX:+UseSerialGC`, which gave the same verdicts as
   the default JVM on 24 mutants; with the default JVM the projection is 118 minutes (the sampled branch). The sampled
   check is 5 minutes; the whole corpus over the expected rows 8 to 15 hours. The inputs differed from item 4's counts:
   72 new must-fail tests (not 69) and 3,053 older ones (not 2,945), of which 667 are raw `.vpr` smoke tests without a
   position map, which the tool cannot mutate. 1,451 mutants ran.
9. **Item 2's sentence on "caught" is corrected** (it contradicted its own gloss): a mutant after which Silicon reports
   exactly the base's errors (the test's `expect:` lines still pass) is a **survivor**: the dropped or weakened row is
   not exercised by that test; a mutant that loses an expected error, verifies, or reports a new error is **killed**. A
   (class, row shape) group survives a set of tests when no test of the set kills it.
10. **What a part owes.** Only the groups whose row shape is NEW with the part (absent from the regeneration before
    the part) and that no test kills are closed before the part's commit, by a twin or by a stated reason; older shapes
    (for example `assert 1 <= 3`, `assert none < t`) go to M4.8's list. Part C's survivors (159 groups, an upper bound:
    62 of its 72 tests were sampled once per class) are triaged and listed.
11. **The class "exhale dropped"** (audit A3's finding 10) survived 572 times in 572: no twin exercises a scope-exit
    or range `exhale`, so `lint_scope_exits` has no replacement in the mutation check and **stays G**.
12. **The freeze keys on the judged line, not on the function** (audit A3, section B: the R helpers are also the only
    gate on quantifiers in three assumed positions, the `requires` of `f__wf` methods, the clauses of bodyless trusted
    user methods, and the facts the encoder adds to every `requires`). A finding prints as a warning only if all of these
    hold: (a) its line is inside a method WITH A BODY whose name does not end in `__wf` and that is not `program_start`,
    `alloc_*`, `zero_arr_*`, `copy_arr_*` or a typed view; (b) the line is an `ensures` clause or a body statement
    (`assert`, `exhale`, `invariant`, the ending row); (c) its text comes from an R function of the classification as
    corrected by A3. Every other finding stays a refusal, the default. A3's corrections to G: `lint_integer_range_consistency`,
    `wf_assert_verdict`, `struct_wf_member_array_row` (missing from the table), `loop_prior_verdict`,
    `lint_duplicate_quantified_clauses`, `lint_scope_exits`, and `struct_wf_prior_problem` (A3's note U3: an `f__wf` row
    whose prior holds the layout row; the implementer's fail-closed reading, accepted; the position test refuses it anyway). **Every `requires` of a method with a body stays G** (A3's
    finding 7: assumed in the body and checked only where the unit holds a call; the owner may relax this; it is the
    fail-closed reading). Question 532's amount and kept-fact pairs sit in G rules, so they stay gates; the third pair's
    application guard is G in a `pf_` body and R in a method's own checked clause (A3, section B; corrected after audit A5). A3's 13
    mutants of assumed clauses become tests that must still exit non-zero after the freeze.
13. **Order** (a deviation from the session plan's step order, listed in its status entry): the tool, its test, the
    `check.sh` line that runs the test and this amendment are one commit; X2, the sorts and Part D follow (their Viper
    linted clean under the unfrozen lint); the freeze lands last, as its own commit, after a scoped re-read of its diff,
    or in M4.5e2's next session if that re-read is not back clean in time.

14. **Built in session 4 and PARKED, not in effect** (the advisor's cut-off: a clean re-read by hour 6.5): the freeze
    was built (a finding is a warning only when an R function's text carries the mark and the position test of item 12
    passes: a body `assert` or `invariant` or an `ensures` of a bodied method, never an `exhale`; a G function's text
    stays a refusal through any R caller; the corrected table `internal/pending/m4.5e2/s4/lint-classes.md` has 126 rows,
    G 94, R 32; 211 existing tests pinned by their (warnings, refusals) split) and is kept as the snapshot
    `refs/tmp/e2-s4-frz4` (`scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/testdata/freeze/`, the table),
    based on `a62e9a36`: it lacks item 15's gates (i) and (j) (`04d141dd`), so it lands by re-applying its diff onto the
    current lint, never by checking its files out.
    **`check.sh` still gates on every finding.** Its four re-reads (A5, A5r, A5r2, A5r3) found no G finding turned into
    a warning by the freeze itself, but each found another lexical route by which a Viper file passes the lint while
    Silicon reads an unchecked assumption (an inhale-exhale assertion, a string or annotation, a block comment, a lone
    carriage return, a digit glued to `inhale`, a `define` macro renaming a domain function); in three of the four, the
    unfrozen lint still refused the repro through a row rule while the frozen one only warned. The lint reads text and
    Silicon reads tokens, so the class is not closed by patching: the gates of item 15 close the routes found, and a
    token-level check on Silicon's own parser is the proposed next step before the freeze lands (an owner question).
    Findings at call lines stay refusals; `loop_prior_verdict` stays G (the quicksort's first spelling stays refused).

15. **Amended after audit A5, before the fix** (session 4, 2026-12-04; the re-read of the freeze found it not clean):
    (a) **a new G rule, independent of the freeze:** an inhale-exhale assertion `[A, B]` anywhere in the Viper is refused
    (any `[` in code that is not `old[<label>]` or a `forperm`'s `[r.f]`); Silicon assumes `A` where the clause is assumed,
    and the lint had no rule on it at all (invariant 4 by another spelling; the encoder never writes one); (b) a scope-exit
    or range `exhale` is never a warning position (item 11: no mutation class replaces it); (c) a G function's text stays
    unmarked when an R caller returns it (`wea_tie_problem`, `struct_wf_member_array_row`, `_offset_range_bounds_problem`,
    `struct_wf_lens_problem`, `quantifier_tie_problem`, `computed_loc_problem`): it is a refusal at every position; (d) a G
    check on a line runs whether or not an R helper on the same line has a finding; (e) A3's note U4:
    `lint_contract_length_counts` and `struct_lens_conjuncts_problem` are G; (f) a line that holds a second clause or
    statement keyword is no warning position; (g) the corrected table's R list lives under `scripts/testdata/freeze/`
    and its test fails when the list is absent; the issues of the audit become tests. A further scoped re-read decides
    whether the freeze lands in this session.
    **(h), after the re-read A5r, also independent of the freeze:** a Viper string literal or annotation (`"`, `@`) is
    refused anywhere outside a `//` comment line: a string may span lines and hold `/*` or `//`, so it could hide an
    `[A, B]` or an `inhale` from the comment-stripped text the other G rules read (A5r showed both; the `inhale` route is
    older than the freeze). The encoder never writes either.
    **(h) extended after the re-read A5r2 (a lexical gate):** each re-read found another place where the lint's comment
    and string handling differs from Silicon's lexer (a block comment spanning lines; a lone carriage return, which the
    lint's text reading turned into a line break while Silicon's `//` comment runs to the newline). So the lint admits
    only the lexical subset the encoder writes, read from the file's bytes without newline translation: no `\r`, no `/*`
    or `*/` anywhere, and no `"` or `@` on a line that does not start with `//`. Then every line is a whole `//` comment
    or code with an optional trailing `//` comment, to Silicon and to the lint alike.
    **(i) and (j), after the re-read A5r3 (one bounded round, no further re-read; both only add refusals):** a number
    glued to an identifier (`0inhale false`: the lint's word patterns see no keyword, Silicon reads `0` then `inhale`) and
    the token `define` (a macro can rename a domain function such as `offset_of`) are refused in code. The encoder writes
    neither.
    **Amended (2026-12-26, record 0081 item 7):** the encoder writes one tagged `inhale`, the least statement. The token
    `inhale` is in the allowed list with it, and a tag alone no longer admits anything: `lint_least` refuses every
    `inhale` and `assume` that is not that statement, tagged or not.

16. **Item 10 in practice (measured in session 4; settled with the advisor):** the newness key, a (class, whole
    folded row) group, is not a usable commit gate. Row shapes are per program (a test's own invariant rows can be
    killed only by that test), duplicate rows mapped to one C line shadow each other (each single drop survives), and
    the twins written to close groups bring groups of their own (101 for Part C's 27 twins); three shape definitions
    gave X2 4, 0 and 0, D3 0, 23 and 91, Part C 70, 112 and 108. **Applied instead:** each check row a part adds is shown
    exercised by a killed mutant, or by dropping a shadowed pair by hand. Flips X2 adds no new row shape (its rows are
    Part X's). D3's two rows: the entry framing row is killed (a dropped row in `old_loop_entry_given_equal.c`, a widened
    one in `arrays_inc_all_offbyone.c`); the entry flag row is a shadowed pair (two `invariant` lines), killed when both
    are dropped (`internal/pending/m4.5e2/s4/d3-entry-row-kills.txt`). Part C's 108 groups of spike S55:
    46 closed by 27 twins, 37 by stated reasons, 25 not triaged and listed for M4.8
    (`internal/pending/m4.5e2/s4/partc-triage.md`).

17. **The token-level check** (M4.5f1 session 1, lane L; audits AL1 and AL1r clean, the should-fix items of both
    taken; supersedes item 14's "proposed next step"). The lint reads text and Silicon reads tokens, so the class of
    lexical routes (items 14 and 15) is closed by comparing the two instead of patching them.
    `scripts/viper_tokens/ViperTokens.java` (built into `build/tools/viper-tokens.jar` by `scripts/bootstrap.sh`, JDK
    17's `javac` and `jar` against the pinned `silicon.jar`; a JDK, not a JRE, is now part of the pin) runs Silicon's
    own `FastParser` with the default plugins of `SiliconFrontend` (their `beforeParse` once per JVM; macros not
    expanded; the text read as Silicon reads it, with `-Dfile.encoding=UTF-8`) and prints every leaf of the parse tree
    with its position and the start of every statement, clause and member. It checks itself: every character lies in
    one leaf or in whitespace or a comment by the grammar's own rule, and a keyword, symbol or identifier leaf is what
    it displays. (The parser keeps only the outermost pair of `((e))` and keeps an expression's parentheses outside
    its children, so the tool takes them from `PExp.brackets` and from the gaps.)
    `scripts/viper_tokens/token_check.py` is a G rule of `lint_file`, on by default in both lint commands of
    `check.sh`, never marked, with no switch; a missing jar or `java`, a tool that fails, exits nonzero, is cut or
    times out, or a record it does not know is a refusal. It requires: (a) the file parses without error or warning
    and the tool's own check holds; (b) on every line the characters the leaves cover equal the non-blank characters
    of `split_source`'s code view, and the code view holds no tab; (c) no two touching leaves are both made of word
    characters, and on every line the code view cut into tokens (a run of word characters, else the longest allowed
    symbol) equals the leaves of the line, so no symbol run can read differently to a rule's pattern; (d) identifiers
    and keywords match `[A-Za-z_][A-Za-z0-9_]*`, numbers are canonical (`0|[1-9][0-9]*`: a leading zero gives one
    value two spellings, so a rule keyed on the text could count one location twice; audit A12r; the corpus has none);
    (e) every keyword and symbol leaf is in `scripts/viper_tokens/allowed.txt` (37 keywords and 29 symbols, exactly
    the leaves of the regeneration and the VIR self-test: 12,484 files, 59,238,002 leaves, with a test, run by the
    full check (not the PR tier) after the regeneration, that fails for a token the table lacks and for an entry
    nothing uses) and no leaf is a string or an annotation; (f) at most one statement, clause (requires, ensures,
    invariant, decreases) or member starts on a code line (the corpus has none with two: 1,605,130 starts). (g) a
    `let` stands only on a line inside the braces of a function, predicate or axiom body (the tool's body ranges): a
    binder elsewhere renames what a rule reads (audit A12r: a `let`-bound instance named like the row's variable; the
    corpus's 30,144 `let`s all stand in function bodies). Both (d)'s canonical numbers and (g) also close the same two
    routes on older shapes (an `owns_block` contract, a `[t.tok]` exemption), which the lint's rules alone accepted.
    **One thing per line** (AL1r, M4.5f1 session 1, with Commit 1): every start is the first leaf of its line, each
    simple statement and clause ends on its start line, and a line with tokens and no start is a bare `{`, `}` or `}
    else {` or lies inside a function, predicate or axiom body (the tool prints each start with its end and kind, and
    each body's range; measured on 12,561 files before refusing: none outside these shapes). Item 15's gates stay as
    defence in depth; item 15 (a), the inhale-exhale pair, is syntax and stays that gate's. Every lexical repro of
    A5r, A5r2 and A5r3 is refused by this check alone (`scripts/test_viper_tokens.py`). Charset: the tool reads UTF-8
    as the lint does; the Silicon command lines of the driver and of `run_tests.py` keep the JVM default, which hides
    nothing: (b), (d) and (e) refuse any non-ASCII character in code, and a `//` comment ends at byte 0x0A in every
    ASCII-compatible charset. **A stale jar:** the jar carries the SHA-256 of `ViperTokens.java`, and the check
    refuses a jar whose hash differs from the source's or that has none, and a file with leaves and no start record.
    Added time: about one minute per lint command at 8 jobs.

18. **Magic wands** (S14): the tokens `package`, `apply`, `--*` and the label `lhs`, and the shapes that may hold them, are record 0077 item 13's.
19. **A break label has a jump to it** (S14, re-read R2; G rule, every method): each `label l_brk__N` has a `goto l_brk__N` before it in its method. Without it a text whose loop lost its test linted clean, and everything behind that
    loop held vacuously: two programs that divide by zero after the loop verified in Silicon (`internal/pending/s14/s1/audit-r2/`). The encoder never wrote such a text. It does not see every loop that lost its test: `internal/notes/s9.md` lists the texts that still pass (re-read R3).

**Amended by M4.8 (session 2, 2026-12-30), before the reading of the corpus run** (the owner's answer (b) to question 2347; `counsel`'s report,
`internal/pending/m4.8/s2/counsel-report-2.md`):
20. **What "a kill elsewhere" compares when the whole corpus is read.** Item 9's group is the whole folded text of a row, which differs from program to
    program (item 16 found the same of the newness key): at 60 % of the run's first phase 3,823 of 5,837 such groups had no kill, and of 40 looked at 34 were
    rows that no test tried makes fail. For M4's acceptance (question 2212) the unit is **(origin, mutant class, error category, message)**:
    - *Origin* is the line of the lowering that builds the check: the `obl` call of a check that a full expression collects (never the line of `emit_full`
      that writes them all), else the `emit_*` call, else the `add` line of `block_rows`; for an `exhale` its line and the jump that it stands before.
      *Message* is the diagnostic of the position map with quoted names and digits folded. The origins come from a private patch of the base that writes
      them beside the map; it is never committed, and its Viper is the base's byte for byte.
    - For a dropped row only a mutant that loses an expected error or verifies counts as a kill. One that keeps every expected error and reports another does
      not (item 9 counts it): an `assert` that passes is also assumed, so its loss can show in a later row without the check being noticed.
    - A unit without a kill gets a test, or a reason of one of question 2212's named classes shown by hand. **Amended 2026-12-30 (question 2348, the owner):** M4's close does not wait for this; the open units are the work of the row
      S22, which runs beside M5 and closes when none is unexplained. A new part's own debt (items 10 and 16) still closes before that part's commit.
      An origin that no row with an expected error reaches has no mutant at all: such origins are listed and treated the same way.
    - The text of a string literal in a message is folded too (it is program text in quotes: 1,150 open units became 1,070). The function-type form of a
      check (`_ does not satisfy _: [permission] ..`) is another category and stays a unit of its own, although the same code writes it.
    - **What this does not show.** One line of the lowering can write a check in several forms (another kind of place, a guard, a quantifier), and one
      noticed form covers the others. The list of forms without a kill and the list by whole text are published with the run (`internal/pending/m4.8/mutation/`)
      and are inputs for S10. A part's own debt (items 10 and 16) is counted as before: this item is for the reading of the corpus.

## Consequences

- `check.sh`'s two lint commands gate on G only; R warnings appear in their output.
- The type witness (0064 item 17) stays in the emitted Viper until a refactor removes the R rules that read it.
- What the lint does not do (0064 item 17's lists, S9's row) becomes M4.8's or M8's only where the mutation check
  shows a survivor; `internal/notes/s9.md` keeps the list.
- A must-fail twin per encoding rule (invariant 2) is now also what keeps a row from being dropped silently;
  test-mutator briefings say so.
