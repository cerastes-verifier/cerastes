# test-mutator #3 (Part P), report 3, 2026-12-11: Audit P's header fixes

**Outcome: S1, S2, S3, N1, N3, N4 applied by hand inside existing header comment lines; no file's line count and no code
line changed; the emitted Viper is byte-identical before and after; `--check-headers` green.**

Files touched (headers only): `tests/memory/verifast/reverse.c` (144 lines before and after), `tests/memory/verifast/sum_full.c`
(155), `tests/memory/negative/sum_full_push_no_bound.c` (152). Their `expect:`/`mode:` lines are unchanged [R: cmp of the first lines].

Edits:
- S1 (sum_full.c): new Adaptation (10): `nodes_get_sum(node->next)` (72) and `nodes_get_sum(stack->head)` (84) become `struct node *next = n->next;`
  (L75) and `struct node *head = s->head;` (L88) then the call on the variable, "an argument that is not a variable is refused, as in
  `verifast/sum.c`'s Adaptation (8)"; the pre-registration's (b) now says "written as VeriFast has it but for the call's argument, which goes through
  the local `next` (see Adaptation (10))".
- S2 (reverse.c Left out): the two lemmas (91 to 100, 102 to 111) and their calls (130, 141) "ARE left out": VeriFast proves
  `ints_append(v, ints_nil) == v` and associativity by induction; here neither is stated or proved, the invariant's step is taken from Viper's
  sequence axioms, which are trusted (`cerastes_seq_concat` a prelude operation, record 0074; S60 (a), (c)), with `seq_reverse`'s definition.
  "the first run confirms or corrects this" removed (the run is done: report 2).
- S3 (sum_full.c Adaptation (2) and negative/sum_full_push_no_bound.c Pins): the bound is kept in the predicate and on `stack_push`
  (S60 (b), question 550); both now say it is a choice, that it could stand on the two sum functions instead (Audit P's
  `audit-p/sum_full_alt.c`, verifies in C23, not kept in tests), and (sum_full.c) that the port proves `stack_push` for fewer stacks than VeriFast's.
- N1 (sum_full.c): "shorter than `INT_MAX`" is now "at most `INT_MAX` elements" in (2) (with "the clause bounds the tail of each node") and in (4).
- N3: the added lines left the mapped entries and are listed under "no VeriFast line": reverse.c 90 (`DECREASES(len(s))`), 104 (`DECREASES(len(node_values(n)))`),
  122 (`struct node *head = s->head;`), 124 (`CERASTES_CHECK(head == NULL);`); sum_full.c 61 (`ENSURES(r, ...)` of `seq_sum`), 62 (`DECREASES(len(s))`), 70
  (`DECREASES(len(node_values(n)))`), 128 (`struct node *head = s->head;`), 130 (`CERASTES_CHECK(head == NULL);`) (the lists stay sorted by line). The
  `reverse.c` 32 : 31 / 34 cosmetic point of N3 is not changed (not asked).
- N4 (reverse.c Adaptation (2)): "so the port checks one thing more than VeriFast: ..." removed; the rows are discharged by `stack_pop`'s `requires`, "the image of VeriFast's `values != ints_nil`".

Proof [R, build/cerastes sha256 c4c6acb656cd22..., the frozen b3 binary, unchanged]: for each of the three files, `tail` below the header is `cmp`-identical to the
copy taken before (`build/m4.5f3/s2/test-mutator-p/idn/before/*.c`); the no-Silicon front-end pass (`--cerastes_verify_selftest=silicon_timeout --keep-vpr`) was run before and
after in C23 and C++20: all 12 `.vpr` and 12 `.map` files `cmp` byte-identical (`idn/before` against `idn/after`). `python3 scripts/run_tests.py --check-headers`:
"8864 of 8864 headers ok, 0 orphan golden files, 1 skipped". No verifier run, no process left.
