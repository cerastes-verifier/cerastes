# Audit C, the re-read of the repairs (S19 session 2, snapshot refs/tmp/s19-s2-c3): report

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = W/build/s19/s2, A = S/audit-c2. L = src/vir/lower.cpp of the snapshot (copy A/lower.cpp). a2 = Commit 1's build. The base 6a648313a2 was not run (no wrong program verified, so nothing needed the comparison).

## Verdict
**B1, B2, S1 and S2 are repaired. No wrong program was reported verified, and nothing blocks the commit.** Two should-fix items; both fail closed.

## Blocking
None.

## Should fix
**1. The joined set is wider than the binding's: right programs are refused by name.** L:25751 to 25766. A clause row that reads a bound local joins the sets of ALL arguments, but `struct_pointer_rows` binds `b__`/`bl__` with the set of ITS argument (L:25286, L:25330). Where the callee has no atom, nothing else carries the all-arguments set, so the row adds a new set and the family may stop being a chain.
- A/loc/n1_noatom_right.c: `int nn(struct W *w, int x) requires(w != NULL)` with `struct W { int n; int m[2][2]; }`, called as `nn(&a[c != 0], h1()) + nn(&b[c != 0], h2())`. c3: `unsequenced_calls`, status 2. a2 and c2: exit 3 ("'not' cannot be used in patterns"). With constant indices (n3): verified on all three.
- Fails closed. a2 does not verify it either, so no verdict is lost.
- Repair (not built): keep each local's own set and join that. By reading, `v.dep` already holds it for `b__`/`bl__`; only `t__` locals need all arguments. The comment "whose set is all the arguments'" is untrue for `b__`/`bl__`.

**2. No test pins the case where the pair row alone reports the error.** The join can put a clause row behind a sibling's store. A/y/y1_both_moved_wrong.c: the callee requires `w->n == *k`, the call is `k7(&a[c ? 1 : 0], q, h1()) + (k = 7) + pos((h2(), 1))`. The store now stands before the clause row (kept Viper, method `f_pass`, lines 50 and 89), so the clause holds and only `unsequenced` is left. a2 says `precondition`, c3 says `unsequenced`. The C9 tests with a store beside the call (c9_b1_pair_*) do not use this form. Add y1 (must fail) and y4 (its right twin: verified on c3, exit 3 on a2).

## Notes
- **N1.** So the error category can change from `precondition` to `unsequenced` on a wrong program of this form (y1, z2). Still an error, at the same line.
- **N2.** Invariant 2: the 45 programs of S/tests-c/c9 are still outside tests/; they must land with the commit.
- **N3.** Record 0086 item 10 (a) and (c) must be changed to what was built, as C9's report says.
- **N4.** The diff adds no inhale, assume or axiom.

## The four questions
1. **B1: repaired.**
   - Every row that reads a bound local has a set that contains the binding's: clause rows by the join; atom, block, instance and getter rows by `adep`; the termination row by PRE(c). In one slot, creation order puts the binding first.
   - A row that moves later cannot open a new hole. The joined set lies inside the exact set, where a2 already places the row whenever the exact sets form a chain. Only effects of the call's own arguments, and stores whose set is already complete, can come before it, and the pair rows cover those stores.
   - The pair rows are built over `written`, the values a2 used, except the quantifier's base, which is a2's local too.
   - Tried: nested calls, two calls, siblings before and after, comma writes, loop conditions, guarded calls, conditional arms, quantifier clauses, by-value leaves, a recursive measure.
2. **S1: the test is right.** `Var`, literals, operators, conditionals, null and domain functions count as state-free, and every `low::dom` name in lower.cpp is a prelude domain function, a global or a literal. `old`, `perm`, a field and any `Fn` count as state and keep the stricter test. Results and snapshots are variables, and a call's targets are checked. A stale index through a global or an address-taken local is `unsequenced` or `precondition` (x/k1 to k4).
3. **B2: no structure pointer without its row found.** The `permission` row is unconditional at a pass, at a return and per leaf of a structure (L:25276, L:25322, L:29707, L:29723). x/m1 (conditional return) gives `permission`; x/m3 (a literal with both kinds) gives `permission` and `lifetime`; x/m2 (`struct N **`) keeps `lifetime`.
4. **S2: no position that neither refuses.** At 257 cells, calls through a parameter, `(*f)`, a table, a conditional, a contract type, a literal argument, a wrapped structure, and with the result discarded or read by member are refused at the call. A real function is refused at its declaration, also when it is only converted. All are accepted at 256 cells, except the conversion of a function without a contract, which is refused for that reason. A function type that is only passed on is accepted.

## Ran
- Silicon on c3, lane `audc2-2` (binary il9c1), 56 programs (28 forms, each with `int m[2]` and with `int m[2][2]`): the 24 wrong ones all give an error at the expected line; of the 32 right ones, 30 have no error in `pass` and two (W_e6, W_e7) are item 1's refusal. None was killed by a limit. Here, one at a time: r/ (14 programs), x/ (9), y/ (4), z/ (9), loc/n1 to n3.
- Silicon on a2: lane `audc2-2a` (14), and here n1 to n3, y1, y4, z2, z3. c2: n1 to n3.
- Emission only: e/ (26 programs, c3 and a2) and the lane's programs (c3 and a2). `order.py` finds no early read in any c3 output I made.
- Regeneration: my own `diff` of S/c9/vpr against S1's a2 gives 12 files: C9's 10, one line each, and static_local_ext_block_borrowed_content (two modes), which equals S1's `c1new` (Commit 1's own change). C9's count of 10 is right.
- C9's lane tables read, not repeated: il9-new2 has 73 `_wrong` programs, none with exit 0; il9-rt3 and il9-rt5 passed 91 and 2.

**Flaws in my own probes:** the lane programs' helper `nn` reads a pointer it does not own, so every lane program has a `lifetime` error at line 24 and ends in exit 1; "right" there means no error in `pass`. The helper `k7` of z/ has an `overflow` at line 15 in the same way. r/t3 is not a right program (its `precondition` and `overflow` errors are correct). r/g4 and the forms q/a1 to q/a4 were refused at emission as `unsequenced_calls` on both builds, so they tested nothing. The two C++20 reference probes were refused by type.

## Not run, not determined
- C++20 beyond eight programs (ycxx/ y1 to y4, k1 and n2; x/m1; r/i1), which give the C23 results. The lane batch ran in C23 only.
- The self-test, native runs, the lint, mutants, and the rest of the tree through Silicon: not repeated.
- The merge with Part B (1965ce83ee): `call()` there still has the older text at the clause rows; I did not build or run a merged tree. Run y/, z/ and tests-c/c9 on it.
- The repair proposed in item 1 was not built.
