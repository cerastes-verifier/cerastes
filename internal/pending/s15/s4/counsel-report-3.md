# counsel report 3 (S15 session 4, before Commit 7, Part P)
**Stop for the commit: 1540 is open. The texts: proceed after the changes below.** 4 questions answered, none sent back. No new soundness finding. No text of the tree or the drafts says that the owner has answered.

**Q1. Sentences that say more than the evidence, or read wrongly** (should fix, unless marked)
1. `memory.adoc:2181-2182` still lists as rejected "to compare it with another pointer" and "to take it in a contract, an invariant or a `check`"; `:2336` still lists `K == p`. All false now for the pointer that the object initialized. Add "except the comparison described below" at both.
2. `memory.adoc`, "The comparison ... is accepted ... in code, contracts and invariants": not in the contract of `main`, of a function without a body or of a `pure` function, nor under `cerastes_old` (pins `reject_bodyless`, `_pure`, `_old`). Say so.
3. `memory.adoc`, "In C++ the pointer must be `static` ... or `const`": an `inline` variable, and a `static` local of an external `inline` function or a template, are refused although `const` (1543). Add them to "Not supported yet", with `*(p + 1)` and `(p + 1)->m`.
4. Notes, same section: `prices` first appears at :2307, so use `small`; "through such a pointer" (:1722) has no pointer before it: "or through a pointer that another file can reach".
5. **Record item 11 (a) and question 1544: "`(&K)->m` written out ... keep their refusal / refused as before" is false.** `(&V)->a` is accepted, as in the base (`edg-backend-report-3.md`; `encoding.md:3283`). Refused are `*K` and `(&V)->v[1]`. The new encoding section ("keep what they did") is right: use its words.
6. Record item 11, the lend: "a range has no such amount and gets a row of its own" and "without them both end in ... exit 3" do not fit the code. The range's liveness takes the own amount (`through_gp` in `lower.cpp`), and without the row the call is still `permission` (the mutation lane; your own draft says it). Also "the call is `permission`" is exit 3 for a structure with array members: point to the limits.
7. Question 1542: "no contract of a header may write it" is false. Audit P's `k05` and `k20` are accepted. Write "no contract that another file can read, where a name has internal linkage", as the record does.
8. Question 1543 ends "the same shape stands in the base": add what `m8.md` says (tried, no wrong claim), or it reads as an unsound base.
9. **Question 1540, before you ask again:** its title says both tests become `verified`, its body says one becomes `error permission @ L13`. The draft positive also adds `CERASTES_CHECK(*gp == 5)`, so it is not his program unchanged: say so. For the self-test case tell him that `const_ptr_init_rej_static_local_pointer` (`selftest_cases112.inc:843`) already pins the program that (a) would give it. (b) should say "is not landed".
10. `as-built-7.md`: "(Audit PL still runs.)" is stale: nothing blocking, SF1 to SF5 closed. For what the lint cannot see use PL's N1: "where `main` alone names the pointer". The figures hold (Q2, 15).
11. Note: `const_stat_struct_reject_static_init.c` cites question 1541 for `&P.x`; 1541 is about members and elements. Cite item 11 alone.

**Q2. What the commit misses**
12. Should fix: `internal/encoding.md` has the encoder's side only. Nothing on the holders through a `gp` (`through_pointers`), the loosened K12 (`ro_pointer_object`), the own amount or the range row.
13. Should fix, tests: no `const_ptr_init_*` test has `(*p).m`, `pv->v[1]` or `*p` of (a) in a contract, the forms added after the advisor's read; only probes do (`x1.c`, `u1` to `u12`). One positive and one must-fail twin. Unpinned refusals of item 11: `&p`, `*(p + 1)`, `(p + 1)->m`, a designation in `main`'s contract, a lemma and a quantifier; `volatile`, `_Atomic`, `restrict` on `p`. Pin the first five; the rest are older rules, a note.
14. Note, `m4.8.md`: add Audit PL's N7 (an unknown `gp` beside a `const` array is refused by the lint: `const_ptr_init_global_external.c` in C++ would turn the check red), N1 and N2. `m8.md`: add the empty range.
15. Confirmed by me: p3 against c6b, 7,054 refusals: 8 texts differ, the two pins of 1540 and the two you name, in both modes. The source diff adds no `inhale` or `assume`. No existing `expect:` line changed.

**Q3. Runs owed under (a). Settled** (no soundness content), all on one build of the final tree, since no binary of p4 is frozen:
- The three `q1540` files in both modes at their final paths (measured on p2 only), the tests of 13, and `const_ptr_init_reject_{extern,folded_const}.c` (their text changed in p4).
- The self-test generator: 0 problems, and its files equal to `p3/st` but for the case.
- Viper of all `const_ptr_init_*` and the three page examples: equal to frozen p3's, then the lint over the texts no lint run has seen (the `q1540` files, 13's).
- `run_contracts.py`, levels 1 and 2, over the new positives and `const_pointer.c`, `const_pointer_switch.c`: the logs show 17 programs, which is the count of the `const_ptr_init_*` positives alone.
- After the page edits: `build_docs.sh`, `check_doc_examples.py --html`, `static-stages.sh`.
- Not owed: the audits, the whole-tree proof, the two lint suites, while `src/` and the lint stay as in p4. A merge that touches them brings the proof back.

**Q4. If he has not answered. Settled: your branch `s15-part-p`, with these conditions** (fails closed)
- Make it before the joined tree is cut, then put the worktree back on a clean `s15`: left in place, the new tests would run in the joint check. Stage by explicit path: `.codex/` and `AGENTS.md` are untracked and not Part P's. No stash. `refs/tmp` is no home, since the cleanup deletes it.
- The commit message says that the branch is red by design (the two pins and `rosg1rej_k12`), and that no `expect:` line was changed. Copy `rec/` and `test-mutator-c/q1540/` into its `internal/pending/s15/s4/`: `build/` is ignored and goes with the cleanup.
- To `s15` itself, because it is true without Part P: `str_result_reject_count.c` (Part S's owed pin, after one run on frozen c6b), the `m4.8.md` hunks, `m8.md`'s bullet on 1541, question 1541. 1542 to 1544 stay on the branch.
- Record 0078 on `s15` already holds item 11 as a rule: add to "As built" that it is not landed and where the code is. Handoff: the first lines, 1540 in full in §8 as open, and the landing steps: merge `main` into the branch, Q3's runs, the proof on the new base, and an Opus re-read if a hunk of `encode.cpp` conflicts (cxx-library edits that file).
- `c163df4f3b` ran 22 lint tests on its exact set, and the plan's §7 asks for both suites: run them on the clean `s15` before the join.
- The alternative, leaving it uncommitted in the worktree, risks the work and dirties the check.

**Checked:** the page, item 11, the three drafts, the `vir`, `check` and `lower` diffs, `encode.cpp`'s in part, the tests' headers, Audits P, P2 and PL, the refusal comparison (recomputed). **From the reports, unverified:** the auditors' and test-mutator's runs, the Viper and self-test comparisons, the HTML check (`docs.log` shows only the Antora build).
**Needs:** the owner's word on 1540.
