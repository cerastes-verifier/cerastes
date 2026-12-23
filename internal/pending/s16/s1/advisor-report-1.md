# Advisor report 1 (S16 session 1): Commit R, rule A, T-C1, T-C2

**Verdict: proceed after the changes.** Settled: 3 (Q1 the rule's form, Q2, Q3). The owner's: 1 (the time rule, from
the brief's last paragraph). Commit R may be cut once the blocking corrections A1, A2 (and C4, if R2 is folded in) are
made. Lane A's code does not wait for the owner.

## Questions

**Q1. The narrower rule in place of rule A.**
- Soundness first: rule A as planned is **unsound**. Option (a) is sound by its argument and fails closed at every
  corner I attacked; its evidence is hand-edited Viper only, no build.
- Ruling: **settled, inside answer 781.** To log: "786 (advisor): record 0055 item 3's drop stands only where the
  covering implicit atom carries the block by an `ensures` block site of its own at the matching place, in the closure's
  shape (C = the carrying terms); with no carrier the site is an ordinary block site on both sides. Both sides of 781
  kept, no `expect:` line, V-A as cut; the owner told at once."
- Conditions: (1) corrections A1 and A2 below. (2) 781's stop stands: the regeneration shows V-A's five programs and
  three cases, return rows only, every `expect:` kept; anything else stops, the refusal as fallback. (3) The owner's
  message states what he has not seen: the planned form verified a wrong program; under a cover that carries nothing
  a body now hands the block to its callers (`b2`, `b3`, `st1`), so the plan's "Not built" line "the caller-side
  clause for a function with a body: M8" holds for carried covers only (a deviation for the status entry); `st2`'s
  class goes from verified to `permission`. (4) Audit A's brief gets findings A1, A5, A6 and Needs 1 as its attack list.
- Why: `closure_cover` (`lower.cpp` 24323-24349) returns `true` for any `cov_of`, and `close_source` (`encode.cpp`
  9634-9662) closes owning leaves of structures only, so `owning int **p` has no site that could carry the block of
  `*r`; under `!cov ==>` nobody gives it where `r == p` (`il-analyst-a/hand/p2.A.vpr:47`). With C empty the site is the
  `char **` control's, existing machinery. Conjunct, return rows and exemption stand under one condition. 781's words
  hold as a superset (the clause kept without a body; a body proves it at least where the result is not the covered
  object). Only three readers of `closure_cover` exist (9517, 24004, 24387): confirmed by grep.
- The alternative: (b) the refusal: sound, rejects every correct program of the shape; the owner chose against it and
  kept it for 781's two triggers. A middle form (a body under an uncarried cover keeps `true` and exempts nothing:
  sound, inside the "Not built" line, keeps the false alarms `b2`/`b3`/`st1`, no cost to callers) is the cheap retreat
  if the owner objects to (3).
- Agrees with the caller: yes, except the time rule.

**T. The time rule (the brief's last paragraph).**
- Soundness first: no soundness content (slow, or a timeout; never a wrong verdict).
- Ruling: **the owner's.** Answer 781 and plan §4 fixed 60 s for the two-call and the three-call test before the
  numbers, with "stop and ask" beyond. Three calls on real cells take 101 s (139 s loaded). Your control is in since
  the brief: 40 s without a cover (`test-mutator-a-report-2.md` §1), so by your own criterion the cost is not the
  clause's alone; the cover multiplies it 2.5 times. Registering three NULL calls instead changes the test after the
  numbers; it does not discharge the rule.
- Default for the 15-minute timer (fail closed): keep (a); `_calls` as drafted (two real cells, three NULL); the
  three-real-cell program parked under `internal/pending/s16/s1/parked/` with the minimum of three runs on lane A's
  binary in "As built" and a line in `m8.md` (`tests/long/` is for runs over 300 s: not its place). Push, text,
  timer; lane A's code goes on. Fixing session: M8 (the cover's case split on the output atom).
- The alternative: 781's refusal: rejects the whole shape to spare one slow caller, while the uncovered control
  already costs 40 s and is accepted today.
- Agrees with the caller: no. The control refutes "the cost is the clause's own".

**Q2. T-C1's split by the caller's atom.**
- Soundness first: no soundness content (both texts exhale only what the caller holds; 122 runs, no keeping twin
  verified, `test-mutator-c-report-1.md`).
- Ruling: **settled.** To log: "787 (advisor): T-C1's row 'a `Reads` cell with a group of its field' is split by the
  function's own atom on the lent parameter: the pre-668 text only where it has a `reads` cell atom on that place and
  no `owns` or `owns_range` atom on it; every other site keeps the own amount. The give-back message alone counts as
  the user's error alone." It is the table's rows 1 and 2 applied to two sub-rows, with row 3's default.
- Why: the message is the one Audit Q quoted for `p3` on the pre-668 tip (`auditor-report-q-1.md` 67), the fact answer
  780 was given on; that it blames the literal is a listed limit, M8.
- Conditions: build the positive form (test-mutator-c's decision 1), not `il-analyst-c-report-1.md` §3's "no
  `Owns`/`OwnsRange` site" alone. Unmeasured, to run on lane C's build before Commit 3: the other argument forms
  `own_param` admits (`p + 1`, `&s->a`, a row, the local copy) and a call inside a loop; a form whose correct program
  does not verify keeps the own amount.
- The alternative: the own amount everywhere: nothing of C1 built, `p3` stays at exit 3, against answer 780.
- Agrees with the caller: yes.

**Q3. T-C2's design.**
- Soundness first: no soundness content; the risk is a correct program sent to exit 3.
- Ruling: **settled: build it, without the CHECK arm, as probed and not as stated.** To log: "788 (advisor): C2 is
  built for the then-branch of `if (a == b)`, `a` the bare parameter or its qualifying local, `b` a group root with no
  element step but the array's decay, for a `Reads` cell site whose argument is `a`'s place; the CHECK arm is left out
  (no consumer); each wider form needs its correct probe first."
- Why: rule 2 uses `formal_param_of_place`, which accepts element and member chains (`lower.cpp` 13772-13832), and
  rule 3 strips any `ElemAddr`. An index can be assigned between the test and the call (`if (p + i == q) { i = 5;
  get(p + i); }`), so "neither side is ever assigned" does not hold, and the group's in-range term is then undecided
  at the lend: the shape of `b_or` and `f_join`. All sixteen probes have a bare parameter or local on each side, the
  argument the tested place, a `reads` `char` cell (read: `tc2/*.c`). A widening costs about six runs of lane C's share.
- Code sites: disjoint functions from lanes A and B, no stop; a deviation of §3's lane C ownership to list. The `If`
  case's insert and erase go in a scope guard (an early return of the lowering must not leave the parameter in the
  set). M4.7's text at 2705, 13788 and 21879 was not read: a line for its Merge M.
- The alternative: the plan's candidate whole: a second rule that changes wrong programs only.
- Agrees with the caller: on the arm and the sites, yes; on "sound as stated", no.

## Checkpoint, Commit R: proceed after the changes

Folding R2 into R is a deviation of order only, allowed if C's corrected text is ready when A's and B's are. Lane A
has the first call: otherwise R goes now and R2 follows. Lane C's gate (20:45Z, no compaction) is unchanged.

**`drafts/0055-a.md`**
- A1 (blocking, lines 11-14). `close_leaf` (`encode.cpp` 9356-9382) nests: a chained site has one null test per loaded
  pointer. Replace "j's list holds an `ensures` block site b' ... merged in its place. It is read from the sites, never
  inferred from the type." by: "the `ensures` holds a block site b' of the same place, that is b' = (j's root, j's
  path, then l's path, then b's steps after o's path), whose guards are exactly j's own guards followed by the null
  test of each pointer loaded on the way, its own last: the shape `close_source` writes, and the only one it lets a
  user's clause take in its place. b' is identified positively from the `ensures` sites, never from the type; any
  other site is no carrier."
- A2 (blocking, lines 25-27). "a caller receives exactly what the contract states, once ... elsewhere the clause does"
  is false where every term carries (the conjunct stays `true`) and for a `static` (its owner keeps the block).
  Replace the first sentence of *Sound* by: "Each block is accounted for once. Where C holds it travels with the
  carrier's own clause b' (back to the caller for an `owning` parameter, kept by the owner of a `static`) and b gives
  nothing. Where C does not hold: a contract without a body states the clause, so the caller holds a token its leak
  row sees; a body whose contract states it proves at each return that it holds the block and hands it over (rows,
  exemption and conjunct under the one condition `<the site's guard> && !C`); a body whose conjunct stays `true` is
  held to the rows and exempts nothing, so a verified one has C or a null pointer there, and its callers, who
  receive nothing, lose nothing."
- A3 (should fix, lines 23-24). Where j closes, another shape never reaches the lowering (`encode.cpp` 9851-9869,
  `unsupported_annotation`). Replace by: "A user's block clause on the covering place in another shape: where j
  closes, the closure pass refuses it; where j has no closure it is no carrier, both clauses stand, and the pair is
  reported by the pairwise row of a contract without a body, or at a body's return on the paths where the result is
  the covered object. Such a body verifies today because the drop hid the pair (fail closed; M8)."
- A4 (should fix, line 16). Add: "A body under such a cover therefore hands the block to its caller, whose contract
  carries the clause (`b2`, `b3`, `st1`: `leak` before); the false alarm of the paragraph above stays for a carried
  cover only."
- A5 (should fix, lines 17-21). After "exempts nothing, as before" add "(a verified body has C or a null pointer
  there: the false alarm above, pinned by `owning_field_cover_fresh_leak.c`)". "the leak row's term stands under
  `!C`" becomes "the leak row exempts the site under `<the site's guard> && !C`". "every other `ensures` site"
  becomes "every other `ensures` site and atom". Add: "The mixed case is reached by a leaf cover over a structure with
  one owning and one plain leaf of the result's type; it has its own pair of tests and its two-call time." The mixed
  row has no test in the 18 drafts (invariant 2), and its callers carry the 170 s form.
- A6 (should fix, line 22). Add: "(on this base a contract whose `owning` parameter carries fails its own pairwise row
  unless its `requires` rules the cover out, so the conjunct is pinned by a self-test case's text; its consumer is
  M4.7's handed-out `static`, record 0076 item 8, at its Merge M)".
- A7 (should fix). Lines 8-9: add "(on hand-edited Viper; no build had the form)". Line 29: add "and the declaration
  sees the same empty C, so that pair of files is closed (`st2`, `st2d`)".
- A8 (should fix; the plan asks for the sites and line kinds in the record). Add: "*Sites* (table T-A,
  `il-analyst-a-report-1.md` §2, §5): `closure_cover` gives C and whether a term does not carry; its three readers
  are the contract's conjunct, the leak row's exemption and `block_returns`' guard. C is stated in the method's
  postcondition and at the return; `block_atom` returns before the conjunct in the other modes. The other readers of
  `cov_of` drop no block and are unchanged (read, not attacked: `m8.md`)."
- A9 (note). Line 2: "hands the block over itself" becomes "carries the block itself". Line 32: name the pin,
  `tests/memory/negative/owning_param_nobody_wf_two_fields.c`. V-A: add "a changed program outside the list is
  classified by the same kinds and listed; one whose `expect:` line would change is a stop (answer 781)".

**`drafts/0065-19d.md`** (T-B holds: the guards at 26194 and 26477/26537 test the very `lroot` the helper tests)
- B1 (should fix, lines 23-25). The count is measured (`lists/vb-count.txt`). Replace the parenthesis by: "(on this
  base 125 programs: 120 tests, 2 doc examples, 3 long tests; and 57 self-test cases; 9 programs and 2 cases in the
  form where an outcome could change; the other 116 text only by the axioms `member_inv` and `loc_nonnull`, which is
  inferred, not run)".
- B2 (should fix, lines 16-17). "(a local declared earlier, a parameter)" becomes "(earlier in the order of the
  places: a parameter, a loaded root, a pointer local declared earlier; probes `g1`, `l3`)".
- B3 (should fix, lines 1-2). Add: "its pin becomes the positive `tests/memory/heap_loop_null_root_receiver.c` (the
  plan's flip F1)".
- B4 (note). The three records cite `internal/pending/s16/s1/...`, which exists only after the close: copy the table
  reports there in Commit R, or accept it as S11 did.

**`drafts/0075-c.md`**
- C1 (should fix, lines 5-6). "whose place the function holds by `reads`" becomes "where the function's own contract
  has a `reads` cell atom on that parameter's place, as written, and no `owns` or `owns_range` atom on it".
- C2 (should fix, line 7). After "reports `permission` alone" add "(one error at the return, the give-back row's; the
  row 'returns without the permission to read `*p`' is not printed, so the message names the group: listed, M8)".
- C3 (should fix, lines 8-9). Add to the list "a `reads` cell held by `reads_range` (one error with either text)" and
  "a `reads` cell with no group of its field". Add: "Measured with the parameter itself as the argument, a `char`
  cell beside one and two literals and an `int` cell beside a read-only array, both modes, no loop; lane C's tests
  run the other argument forms and a call in a loop before Commit 3, and a form whose correct program does not
  verify keeps the own amount."
- C4 (blocking for R2, lines 14-19). Replace "`a` is the parameter's own place (the session-9 paragraph's: ...)" by
  "`a` is the parameter itself or the pointer local of question 670, with no element, row or member step", and add
  after "recursively": "with no element step but an array's decay". Replace "Nothing is assigned ... ever assigned."
  by "Neither side is ever assigned and neither has an index, so the equality still holds at the call. It applies to
  a `reads` cell site whose argument is `a`'s place; a wider form is added only with its correct probe."
- C5 (should fix, lines 23-24). "(a correct program has no use for it: only an `if` can have given the alias)" is
  wrong: an early return or a loop's exit gives it too (`d_early`). Replace by "(left out: it would change only the
  category of a wrong program's verdict)".

## Checked
Read: the plan (Context, §1 to §4, §7); `internal/questions.md` (the standing rule, 780 to 785); handoff §4, §8;
record 0055 item 3, 0065 19b, 0075 item 9; the six reports and `test-mutator-a-report-2.md`; the three drafts;
`lower.cpp` (`closure_cover`, `cov_of`, `block_atom`, `leak_exemption`, `block_returns`, the wf pairwise row,
`add_place`, the heap place, `own_param`, `formal_param_of_place`, `predicate_decl`'s one caller); `encode.cpp`
(`close_source`, `close_leaf`, the `owning` parameter's atom); the hand-edit scripts, `bodies-hand.log`,
`hand/p2.{A,N}.vpr`; `lists/v{a,b}-count.txt`; the T-C2 probes' tests and calls.
Taken from the reports, not on disk as logs: the Silicon outcomes of `p1`, `p2`, `p2b`, `p4`, `p5` under both forms;
the five V-A tests' hand-edited outcomes and times; every timing. `vafind.py` keys on the spelling `==> true`: a
dropped site written without a null test would escape it, so the regeneration is the proof, not the list.

## Needs
1. One hand-edited run of `owning_param_nobody_leaf.c` in the narrower form (test-mutator-a, lane A's share): the
   clause now reads `*r` under a two-leaf cover, which no probe ran; "Contract might not be well-formed" there means
   0054 item 7's routing (`lower.cpp` 15489-15505) or a refusal belongs in the record before code.
2. The mixed row's pair and two-call time (A5); a must-verify candidate for A6's row: the carried contract with
   `requires(p == NULL)` (one run).
3. Lane A's three-real-cell time on its own binary, three runs, for the owner's question.
4. For the close: the plan's note "record 0076 item 8 (B)'s reason is gone" holds for uncarried covers only, and
   "never drop without a body" must not be written (M4.7 draws no pairwise row for a `static`-rooted site;
   `il-analyst-a-report-1.md` §6b, §8).
