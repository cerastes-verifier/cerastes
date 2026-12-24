# Re-read 2: Part V's lint and the reader's change of question 1212, snapshot v3 = 62c0f3e905 (src against v1 f4946b9c57, the lint against Commit 1 ef2ed86763)

2026-12-24, 18:00Z to 18:25Z. soundness-auditor (Opus). [R] = run or read by me this session, [I] = inferred. Probes `audit-r2/p`, outputs `audit-r2/out`, `audit-r2/vpr`, mutation logs `audit-r2/mut`.

## Verdict: NOT CLEAN for landing, one blocking item without soundness content. The lint of the `if` over a chain and the reader's change are sound as far as tested
No wrong program verified, and no text was accepted that Commit 1's lint refuses, other than item 18's `if`. The `src` diff adds no `inhale`, `assume` or axiom.

## Blocking
**R2-1. The lint refuses the Viper of the snapshot's own new lemma pair, so the Viper lint stage of `check.sh` will be red.** [R]
- Files: `own_via_lemma_holder.c` and `negative/own_via_lemma_holder_check_wrong.c`, both modes (4 `.vpr` files of `v3/vpr`), one problem each at line 49:
  `an assignment in the body of lemma f_head_small__1 writes a local v_<name>__<k> or a temporary t__<k> and nothing else`.
- The line is `eb_1 := loc(member(p_s__0, 0), 0).v_ptr_struct_0_node`: the entry snapshot of a `requires` place that is read through a pointer (`cerastes_reads(*s->head)`; decision 0045 item 14).
- Cause: `LEMMA_ASSIGN_RE`, `scripts/lint_viper.py:20629`, used by `lint_lemmas` (L3). The rule is older: Commit 1's lint refuses the same files, and the base's Viper of them. No lemma of the corpus had such a place before (of 214 lemma files in `v3/vpr`, only these 4 hold an `eb_`).
- Fix, tried in memory only (`audit-r2/lem.py`): let L3 also admit a target `eb_<N>`. The 4 files are then clean, and so are my three other lemma probes. `lint_ghost_refs` still judges the value in a lemma: `eb_1 := p_s__0` stays refused. It needs a must-fail lint test, and the sentence of L3 in the docstring.
- Not run with the fix: the lint suites and the whole regeneration. The harness run of the pair (30 passed, in the orchestrator's state file) does not see this, since it runs no lint.

## Should fix
None.

## Notes
- **R2-2. An older false alarm of the lint, not of this diff** [R]: a ghost statement that passes a heap value to a lemma, `CERASTES_GHOST(one(s->head->value))`, or a lemma that does so, is refused by the lint (G5: "the character `.` stands in no value of a ghost local"). Same on the base's Viper with Commit 1's lint. `p/l1_order.c`; the program verifies. No corpus program has it.
- **R2-3. What the text does not tell** (the lint's docstring says so for the first): accepted are another member index at the first step under a holder, and also under a node variable that has no `unfold` of its own in front. Accepted too is another variable of the method as the root, an integer one included (ill-typed Viper, which Silicon should refuse [I]). None has soundness content: Viper checks the `unfold`.
- **R2-4.** `memory.adoc` lists "in a loop" for `s->head->value` and does not name a lemma. The record and `encoding.md` do.
- **R2-5. Time.** `p/a1_adjacent.c` (37 chain blocks) had no result in 300 s, at a load near 75. Its list functions, split off, verify in 6 s and 19 s; what is left is one function over a tree and a list together. That fits Audit U's U-5.

## 1. The lint of the `if` over a chain: sound
- **By the code** [R]: the new branch of `lint_list_blocks` is entered only for an `if` whose last conjunct is `perm(P(<path of one or more links>)) >= write`. Commit 1 refuses every such `if`, because its form asks for a bare variable. The other change (`names_struct_pointer_cell`) only refuses more. So nothing else can newly pass.
- **Mutants of the block**: every C23 corpus file with a chain (37) with a reduced set, and self-test files and fixtures with the full set; 8,105 mutants, 290 accepted, all of these kinds:

| Accepted | Count | Why it is no finding |
|---|---|---|
| head and body changed together to another path | 184 | the block of another well-formed chain, or item 6's block; see R2-3 |
| message of the map entry, or a second `internal` entry on the head's line | 57 | Commit 1 accepts the same on a variable's block |
| an empty `else { }` on its own line, or a comment behind `}` | 34 | the same; an `else` with a statement in it is refused |
| the whole block dropped | 15 | presence is `viper_mutate.py`'s |

  Refused without exception: a conjunct dropped, doubled, weakened, negated, replaced by `true` or exchanged; other grouping; `||`; another first cell; another predicate; head or body alone over another path; `null`, a temporary, a formal or an undeclared root; an amount below `write`; `fold`; two `unfold`s; any statement added to the body; the block doubled; a map entry that is missing, doubled or of a user category.
- **Places** (3,663, over fixtures, self-test files, corpus files and a nested loop of mine): the block was accepted at 1,099, and at every one of them Commit 1 accepts item 6's block over the same root. This covers landings, loop entries, back edges and nested loops.
  - Refused: inside a fold on demand, behind `label l_end` or a leak row, in a loop that does not hold the root, in a loop without the root's own block in front, in a lemma, in a `__wf` method.
  - Accepted, as for a variable: behind the statement it serves. It hides no leak, since the leak rows stay last.
- **False alarms:** none on 4 probes with 73 chain blocks (adjacent statements, two holders, holder and node in one statement, nested `switch`es, loops, C++ namespaces) [R].
- `ChainUnfoldTests`, `DeepFoldTests` (34) and `ChainClassTests` (3) pass. The six `chain_*` fixtures are what v3 emits; their maps name lines 3 lower, as their headers say.

## 2. The tighter plain block site: sound, no false alarm
- All 1,367 files of `v3/vpr` with a list predicate: clean but the 4 of R2-1 [R].
- Dropped units: 88 mutants in the 30 C23 files with two roots in a clause, 0 accepted. Beside a list of another type (no corpus file; `p/t1_two_types.c`): 3 of 3 refused. Commit 1 refuses these too, because both predicates are declared in the file; the case with an undeclared one is covered by the unit test only.
- A structure with a non-owning pointer to a structure beside a list is refused, as the record's clause says.

## 3. The reader's change (question 1212): sound
- The `src` diff against v1 is `holder_chain_opens` and its one use, plus Part F's landed fixes (`lower.cpp`, self-test cases) [R].
- **Lemmas:** C and C++20, a lemma called from a lemma, two links, two holders' links, `if`, a local, a call argument, a lemma as the last function: each lemma's Viper equals the base's, method by method; v2 refused these files.
- **State:** functions before, between and behind lemmas open their chains, and so do ghost statements and `check`s in ordinary functions. The reader's context is made anew for each function (`cx_ = Ctx()`), the loop stack with it.
- **Unchanged:** a lemma over a node variable (`n->value`, `n->next->value`), one whose contract holds a list, and a `switch` in a lemma are refused as on the base.
- In Silicon: `l1_order.c` (C23), `l7_tree_two_leaves.c` (C23) and `l6_ns.cpp` verify; `w1_lemma_wrong.c` is refused; `l2_two_links.c` has one true overflow of mine, on the base too.
- v3's regeneration equals v2's but for the pair's 4 files. Its rejections equal v2's, and differ from the base's by the three new reject tests.

## 4. The flips and positives: verified on v3, C23 [R]
`own_list_limit_load_deref.c`, `own_list_limit_switch.c`, `own_via_read.c`, `own_via_free_leaf.c`, `own_via_loop_peek.c`: verified, 7 to 15 s. Also the lemma pair (verified; `check` at L22) and `own_via_loop_peek_skip.c` (`leak` at L27).
`p/a3_loops.c` gives two `termination` errors, 0071's listed limit of a write into a node that is folded back in a loop.

## Not reached
- The lint-owner-b's report 1: not there at 18:24Z. The whole lint suites, and the lint over the files without a list predicate.
- The full mutant set on the corpus files; C++20 texts in the mutation runs; the last places of two placement runs (stopped by me; the landing fixture was finished).

## Against the rules, and processes
- My first mutation batch was put in the background with `&` behind an `xargs -P 4`; I stopped it and restarted it in smaller sets. Short checks ran beside four lint processes, so up to 5 were live at times.
- My imports may have left `__pycache__` files in `v3-wt/scripts`. Otherwise I wrote only in `audit-r2/`, my scratchpad and the copy of this report, `auditor-report-5.md`.
- No process of mine is left. Verifier runs: at most 2 at a time, all through `memrun`; the no-Silicon hook runs went without it.

## Addendum: the fix of R2-1 (refs/tmp/s13-s1-c2 = ef4b2dabc1 against v3), 18:32Z to 18:35Z
**Verdict: R2-1 is closed; the blocking item is gone. One small should-fix (R2-6).** The diff touches the lint, its tests and one fixture only. [R] throughout unless marked; `audit-r2/c2.py`, `c2b.py`.
- **Emitted files:** the four files of the pair are clean, and so are my lemma probes with one to four snapshots, conditional atoms included (`l2`, `l6`, `l7`, `l8`). `l1` keeps the 6 older problems of R2-2. The fixture is v3's output, byte for byte. `LemmaEntrySnapshotTests` pass.
- **Against an ordinary method** (the same text with the marker `C/C++ function`, judged by v3's lint): 40 mutants. None is accepted in a lemma and refused in an ordinary method.

| Asked | Answer |
|---|---|
| another value | refused: a formal, a conditional with a variable arm, `old`. Accepted, as in an ordinary method: `null` and any text that ends in `.v_ptr_<type>` |
| another place | refused at all 57 later places and before its declaration; accepted before the parameters' copies |
| a second assignment | refused: twice, later, and on the same line |
| a target read before it is written | accepted: a snapshot through a copy not yet made, itself, or an `eb_2` that reads `eb_1` one line too early |
| memory the lemma does not read | accepted: another member, the second node, an unset temporary. Viper needs the permission for the read, so it should fail there [I; no verifier run] |

**R2-6 (should fix, not blocking). A second statement on the snapshot's line passes, a store to memory included.** `eb_1 := null loc(member(p_s__0, 0), 0).v_ptr_struct_0_node := <a leaf>` and `eb_1 := null goto l_end t__0 := <a leaf>` are accepted by c2; v3 refused both in a lemma.
- Cause: `ref_read_ok` looks at the END of the value only (`REF_FIELD_END_RE`), and Viper needs no separator between statements [I].
- The gap is older for the target `t__<k>` of a lemma and for every ordinary method, and the encoder writes no such line. But L3 is the rule that says a lemma writes no memory, so the new admission should not share it.
- Fix, tried in memory (`c2b.py`): the whole value is `null`, one place read, or one conditional of those. It refuses all six forms I tried and keeps the 11 emitted files clean. Needs the store as a must-fail test. The older gap: a line in the notes.
