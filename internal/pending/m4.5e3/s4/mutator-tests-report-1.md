# mutator-tests, report 1 (M4.5e3 session 4)

S = W/build/m4.5e3/s4. Base: S/frozen/base (abeeeb3ef8).

## /tmp quota (14:25Z)
- Three of my Bash calls failed with EDQUOT; all scratch since is under `TMPDIR=S/tmp`. The two owed tests were run again after the switch (`S/mutator-tests/run2/list.log`): 12 passed, 0 failed. The T-F capture ran until 14:23Z: 7,114 files, none empty, each with its error line, all exit 2.
- Load average 81 at 14:09Z on this machine.

## 1. T-F (S/t-f.md)
- Corpus (7,114 rejection runs, raw texts): F-2, F-3 and the text-only list, nothing else.
- Self-test: `T-F OUTSIDE` `fqm_lower_global_array_argument` (`selftest_cases109.inc`): F3 accepts that program. il-analyst-V has reported it with a proposal. F2's self-test side cannot be checked before the code.

## 2. Owed tests, in the tree (untracked, `git add -N`)
- `W/tests/memory/forall_list_steps.c` (verified) and `W/tests/memory/negative/forall_list_steps_wrong.c` (8 rows). `run_frozen.py`, `-j 1`: 12 passed, 0 failed, both modes, native-ok clang and GCC. `--check-headers`: 15685 ok.
- One pre-registration corrected after the first run (the header says why): W4 (read and dereference of an unwritten link) gives `uninitialized`, `null-dereference`, `permission` and `check` at its line, not `uninitialized` alone.

## 3 and 4. Drafts: S/mutator-tests/drafts/ (23 files; the cap is 24, and 2 more stand in the tree from point 2)
Land with `python3 S/mutator-tests/fill.py S/mutator-tests/drafts S/mutator-tests/filled` (headers `L?x` are filled from the `// <- x` marks), then copy `filled/` into `tests/memory/`.
Every draft was refused on the frozen base in both modes (exit 2). The two reject files match tag and line exactly, with no front-end warning. No draft has been run against the new code.

| File (positive: verified) | Expected rows of its twins (line numbers in `S/mutator-tests/filled/`) |
|---|---|
| forall_global_contract.c | `forall_global_contract_facts_wrong.c`: division-by-zero 27, 36, 45, 53. `forall_global_contract_reject.c`: 6 rejected pins. `forall_global_contract_wrong.c`: precondition 40; postcondition 51, 59; permission 62, 67 |
| forall_global_contract_struct.c | `forall_global_contract_struct_wrong.c`: precondition 38; postcondition 48; division-by-zero 52; permission 59 |
| forall_member_code.c | `forall_member_code_wrong.c`: check 38; out-of-bounds 45, 89; uninitialized 56; invariant-entry 64; invariant-preserved 76; permission 89. `forall_member_heap_loop.c`: permission 27 |
| forall_member_contract.c | `forall_member_contract_wrong.c`: precondition 62, 73, 79; postcondition 90, 98; permission 101, 107, 115, 123. `forall_member_facts_wrong.c`: division-by-zero 42, 51, 61, 70, 79, 88, 96, 106, 113. `forall_member_reject.c`: 17 rejected pins |
| pure_global_contract.c | `pure_global_contract_wrong.c`: precondition 32; postcondition 39; permission 43, 48 |
| pure_global_quantified.c | `pure_global_quantified_wrong.c`: precondition 28, 33, 39, 51 |
| pure_member_contract.c | `pure_member_contract_wrong.c`: precondition 35; postcondition 42; permission 46, 52 |
| pure_member_global.c | `pure_member_global_wrong.c`: precondition 36; postcondition 43; permission 47 |
| pure_member_quantified.c | `pure_member_quantified_wrong.c`: precondition 31, 37, 44, 57 |

Worst cases, each a `division-by-zero` that verifying would mean unsound: p[1].val[0] against p->val; p->val against q->val; w->t.val against w->val both ways; gt.val against p->val and against gu.val; a formal array against a member whose number is the formal's; a global against a formal and another global; owns keeps nothing; reads(p->len) keeps nothing of val. Plus the old-value write (postcondition) in each family.

## Predictions to watch at landing (correct once with a reason only if the code is right)
1. `second_element` frames `p->val` by `reads_range(p, 2)` (a `reads` atom beside a range of the same parameter is refused today). On the base a range does frame the single reads `p->val[0]` and `p[1].val[0]`. If F2 does not take a range atom as a site for the quantified `p->val`, that function gives `permission` at the quantifier instead and no longer tests the tie: tell il-analyst-l.
2. Past the bound: `permission` in a contract (mutator-ts's roots.md: a contract has no bound row), `out-of-bounds` alone in a `check`, `permission` and `out-of-bounds` in a loop.
3. `owns(t->val)` frames and `reads(t->val)` keeps (item 5 (d)): `fill_values` and `divided_values`.
4. `pure_member_global*.c`: edg-backend's gates-design builds `gs.a` applications. If refused instead, move `pure_member_global.c`'s function to a pin and drop its twin.
5. The `*a` pins assume `unsupported_annotation` (today's refusal at those lines is the member or global gate, not the `*a` rule), and a refusal by check.cpp in a file whose other rows are the encoder's would not be reached: if so, move it to a file of its own.

## Added after the coordinator's message
- Item 10, at `p->val` and at `g`: `pure_member_quantified.c`, `pure_global_quantified.c` and their `_wrong.c` (`precondition`: the `f__wf` row in an `ensures` and in a `requires` with nothing about the array, under `owns` after the call, and a `check` over an element of -1; T-S's x_appqrow is the first).
- Calls that pass `&s`, `&w->t` to callees whose clauses name a member (il-analyst's trap 13): `use_local`, `use_inner` in `forall_member_contract.c`, `unfilled_local` in its twin.
- The page examples, `S/mutator-tests/drafts-doc/`: the orchestrator's two unchanged, `forall_global_error.c` (the quantified `requires` left out: `division-by-zero` L13, **run on the base: matches, both modes**) and `forall_member_error.c` (the loop writes 1: `invariant-preserved` L22, tag `bad`). The other three are refused on the base, so **not tried**: they wait for the open gates. Nothing is in `doc/` yet. `forall_member.c`'s `clear(&s)` is the same trap-13 call as above.

## Not covered yet
- A callee's quantified clause that reads `*a` or `a[0]` (item 10 (ii): refused) has no pin: add it when the refusal's stage and tag are known.
- The plan note "`p` must be bare at a call" (`forall_parameters`) concerns applications of `pure` functions only, and such a function cannot hold `p->a` (F2 refuses it in a `pure` contract; no `pure` function takes a structure pointer but a getter): no pin written. Ordinary calls with `&s` are the positives above.
- No test pins that the application keep fact (iii) is not written for these arguments (a false alarm, fails closed).
- Not built, pinned in no draft: `(int *)p->a` (edg-backend's table: stays refused).

## Runs
Direct `cerastes verify` through memrun, one at a time; the pin and draft runs stopped before Silicon. Silicon ran for the framing probes (`probe/p1.c`, `p3.c`, and `p2.c`, which had no verdict in 300 s on the base: two `reads` atoms with `q == p + 1` and a read of `p[1].val[0]`) and for the two owed tests. One rejtexts pass, `-j 6`, no Silicon. Counsel: 0 calls.
