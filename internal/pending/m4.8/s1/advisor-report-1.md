# Advisor's read of record 0088 (draft), M4.8 session 1, Fable call 1

**Verdict: proceed after the changes.** Item 1 is sound as a rule; item 2 holds only with B1 and B2. Three blocking
sentences, then file. Questions: 4 settled, 0 the owner's (Q2's sentence goes to his review through the log).

## Blocking (each is a sentence in the record; B1 and B2 also a few lines of Commit 2)
- **B1, item 2c: `mutate.py` is the case the plan's condition asks for.** `scripts/mutate.py:2369` counts status 1 as
  `killed` and reads no output; status 3 is a tool failure "which fails the run" (l. 81), and the full mutation run is
  an acceptance step (`check.sh:148`). A mutant has a user error by construction, so every internal row a mutant
  breaks in its own function would become a kill. `harness-n.md` l. 46 says "No change needed": wrong. Sentence:
  *"Every reader of the driver's status reads the note too. `mutate.py` counts a mutant whose run ends with status 1
  and a note as a tool failure, as status 3 was before this record; its self-test is a fake driver that prints an
  error and a note with status 1. A session's tool that sorts runs by status (the differential's runner, a table, an
  auditor's probe) gives a run with a note a class of its own."*
- **B2, item 2c: the new header line is an expectation.** Nothing in the draft stops a later session from adding
  `internal-note` to a failing must-fail test. Sentence: *"An `internal-note` line is an expectation (invariant 1): it
  is written only in the test of an entry that a record names (2e's today), never to make an existing test pass.
  `run_tests.py --check-headers` holds the list of files that carry one and fails on any other."*
- **B3, item 1b: the parenthesis is not true as written** ("an undecided value agrees with each": not with the letter
  of C, where a pair it does not name is undefined, not unspecified; and C++ orders nested members, it does not leave
  them unspecified). Replace by: *"The reference is the order of addresses inside one complete object: CH2O's Def.
  6.3.1, and C++ [expr.rel]/4, which orders such a pair or leaves the answer unspecified and never makes it undefined.
  ISO C's words (C17 6.5.8p5) name fewer pairs: members of one structure, elements of one array, one past the end only
  of the same array. For a pointer one past a member against another member, and (if "members of the same aggregate"
  is read without recursion) for nested members, elements of an array of structures and rows, cerastes accepts in code
  a comparison that the letter of C leaves undefined, and proves the code for both answers, or off the edge for the
  one answer every layout gives. Reporting those pairs is the fail-closed alternative, not taken (2201 (a), the plan's
  Part P)."* Log it in `internal/questions.md` soundness first, as settled without the owner.

## Questions
1. **Soundness: no wrong program found; fails closed where undecided. Ruling: settled, file item 1 with B3 and the
   should-fix sentences.** Why: under one reading all axioms and facts hold and `C(p<q)` is the address order:
   `lvloc` facts name only roots (`lower.cpp:16139`, `17523`; `member_lv` in `prelude.cpp:222`); no emitted fact
   names `parent_of`/`index_of` of a root (the only readers, `lower.cpp:8008-8018`, `20698-20719`, test the result
   against a built term); orderings need one pointer type and refuse row pointers (`check.cpp:13630`), so a root never
   meets a member under one `lvloc`. Edge and strict `<=`/`>=`: right, given size > 0 and offsets in [0, len]
   (refusals read at `encode.cpp:1302`, `65188`, `65701`). Two meanings: each node has one formula on both sides, and
   the new clause meaning implies the old (S kept, `!C` stronger than `!S`). Strings' trust: `plain_part`/
   `conjuncts_of` (`check.cpp:14278-14308`) and `bare_clause`/`clause_chain` (`encode.cpp:36079-36115`) peel a
   subset of what the pre-pass looks through, and read only `&&` spines and the right of `r == NULL ||`. Trusted
   `ensures`: the machine's `!(a<b)` gives `!C` (also with a null operand); a positive `!!` there gives C, weaker.
   Function-pointer types: conformance is proved in the dispatcher, each side from its own nodes. Alternative: none
   needed. Agrees with the caller: yes, after B3.
2. **Soundness: (a) is wider than the letter of ISO C, equal to CH2O and C++; (b) fails closed. Ruling: settled, (a)**,
   because the owner's approved text says it (plan §6 Part P: "in code (its obligation becomes 'one complete
   object')", and the edge rule; 2201 (a)). Not mine to re-decide; the record must say it (B3) and the log must show
   it to him. Alternative (b): one condition in the row, a reversal of the plan, his word. Agrees: yes.
3. **Soundness of the tests: as drafted the record does NOT hold in one place (B1); with B1 and B2 it holds.** I found
   no case the rule itself cannot close, so this is not the plan's stop: build it, and do not build it if `mutate.py`
   cannot change in Commit 2. Why it otherwise holds: any note in a test that lists none fails, whatever the driver
   attributed (so the row's owner matters to users, not to tests); status 0 is impossible; `rejections.py:226-246`
   already calls status 1 a mismatch; the join's proof and `viper_mutate.py` do not read the driver's status;
   `run_contracts.py` reads headers. "Every failure is an explained internal row" is the right condition. The owner
   of a row is tight enough with S4. Agrees with the caller: no; the caller missed `mutate.py` and invariant 1.
4. See "Should fix" and "Notes".

## Should fix (sentences; no stop)
- S1, "Why it is sound": *"The reading: `lvloc(b)` is the liveness cell of the complete object that holds `b`;
  `parent_of` and `index_of` of a root stand in no axiom and no emitted fact, so the reading gives each root a parent
  that is no structure's slot, and a root against a member falls to `rank`; `rank(r)` is the address `r` had while its
  object lived."* (The draft's "cannot be proved either way" is about provability, not the reading.)
- S2: name the three premises of the sibling case: declaration order is address order (unions, bit-fields, bases,
  non-public and anonymous members, `packed` refused), no member of size 0, offsets in [0, len]; put the lifting
  rule into the `m8.md` rows of the zero-size forms.
- S3, Amends: add 0037 item 12 (why a negated ordering in a trusted `ensures` only weakens now rests on 1a).
- S4, 2a: *"The test is made for each error Silicon reports, before equal texts are merged; the function of a user
  error is that of its own row in the `.vpr`, not of its C line; a head counts when its whole name is
  `f_<name>__<digits>` with or without `__wf`, and the row stands at or below it."* Driver self-tests: a row under a
  `function` or `fnptr_call_N` head behind a method with a user error; one text in two functions, one unexplained;
  an explained row beside a time-out.
- S5, 2c: today the harness drops every `note:` after an error (`run_tests.py:2108-2111`), so a changed beginning of
  the text would blind all must-fail tests once no listed test is left. *"`cerastes --selftest` prints one note
  rendered by the driver's own function, and the harness's self-test requires that line among the internal notes;
  the listed words are the row's whole message."*
- S6, tests: `ensures(!!(s <= r) && !!(r <= s + cerastes_strlen(s)) && cerastes_string(r))` refused (pins that no
  reader peels what 1c files as C); `trusted_ptr_cmp_order_weak`'s `le` called with two members in order gives
  `r == 1`, with the edge pair does not.
- S7, "What a user may notice": `!(p < q)` over two blocks of one object no longer verifies (check, invariant,
  callers of `requires(!(p < q))`: T-P L22, `need_nlt`, L530); a positive ordering in a position of C's order of an
  assumed clause no longer says one array; `p <= q || !(p <= q)` is no tautology; and in 1e: with two null pointers
  `check(!(p <= q))` verifies although C++ makes `p <= q` true (known: `check.cpp:1084`, `1160`): name it, `m8.md`.
- S8, the nets: `rank` joins the lint's closed list, and an axiom or a contract line that names `rank` is a lint error.

## Notes
- 2e: no M4.8 test for E12 (S19's; T-0 note 2: whether its two `permission` errors are right is not established).
  E10's note is L7 in C23 and L6 in C++20 (`t0/out/e10.*.err`): the test needs one line for both modes.
- Context: "C23 6.5.9p6" clashes with 0028 item 3, which uses 6.5.9p6 for equality (C17 numbers; relational is
  6.5.8p5 there). 1d says "three places"; the notes list five. The tables' paths under `internal/pending/` do not
  exist yet.
- `S/t-p/zero`: a1, a2, b1, c1, d1, e1 have no output on disk in either mode; I took the refusals from the code.

## Checked
Draft; plan §2, §6; questions 1709, 1710, 2201 and the standing rule; `part-p.patch`; T-P (117 rows) and T-0;
`harness-n.md`; both agents' reports and notes; records 0028 (3, 16), 0065 (5, 7), 0011 (8, 9, 11, 13); the code
lines cited above; `report.cpp:137-273`, `pipeline.cpp:40-107`; the prototype's Viper (`t-p/txt`).
**Unverified, from the brief or reports:** the 6,085 count; "no ordering node is copied"; the whole-tree
regeneration (owed); that no other reader trusts an ordering's "one block".
## Needs
Nothing that blocks. For Audit P: a function with `requires(!!(p <= q))` under a type with `requires(p <= q)`, and the
reverse; the paragraph number of C23's relational rule.
