# il-analyst-v report 1: Part F1a in the checker, and its self-test cases (M4.5e3 session 2, record 0082)

Files changed: `src/vir/check.cpp`, `src/viper/selftest_cases109.inc`, `selftest.cpp` (one call), `selftest_cases43.inc`
(one case). `vir.h`, `vir.cpp` unchanged. No commit, no counsel call, no wrong program or contract seen to verify.

## The gates (check.cpp)
- `forall_member_read` (new; asked by the `Deref` rule when the read is no `p[e]`/`*p`): ctx `requires`/`ensures`; function
  not `pure`, not a predicate (a lemma and a trusted function pass); `bound_read` answers Class or Unindexed with member
  steps; the ForallArg points to a structure of the program with `element_arrays_direct_scalars` and not `struct_has_marked`
  (so no `owning`/`ref_to_uninit` member); steps by nested structures, the last a bool, integer (enumeration, function
  pointer included) or pointer of the read's type. Else: today's message. VIR has no bit-field or union.
- The admitted `MemberAddr` steps go into `forall_member_steps_`: the body whitelist and the `MemberAddr` contract root
  admit those nodes only, so `&p[i].x` as a value keeps the whitelist's message. `contract_struct_element` accepts a
  ForallArg base (the root test of `Deref` follows).
- Whole structure `p[i]`, `p[r]`, `*p` as a value: refused by its own message, before the path rules.
- `marked_reads`: a read with member steps is recorded by the argument's root (`forall_arg_root`, offsets included);
  a read without them as before.
- `forall_trigger_sets`: product over the read classes of the distinct leaf paths, more than 8 refused; states not counted.
  check.cpp has no tags; the tag is the encoder's.
- **What keeps loops and `check`s shut:** `forall_member_read`'s ctx test (their ctx is `Annot`); `forall_shape`'s loop
  rules are not edited. `&p[i]`, `p + i` as values: the `ElemAddr` contract rule, unedited. `p[i].a[j]`, a load in the
  chain: not Class/Unindexed (`Unmatched`), so today's message. A pure function's applications: no rule edited.

## Flip (plan §2)
`e2c4b_rej_forall_struct_pointee` (43): re-pointed to `p[i].a[0]` (struct P gets `int a[2]`), same expected text. With the
gates open its old program is accepted; `fqm_offset_argument` is its positive form.

## Self-test
52 lowering and 15 rejection cases `fqm_*`. **Floors for `scripts/check.sh` (edg-backend's): VIR_CASES_MIN=5743,
VIR_REJECTIONS_MIN=1811.** Last run on the tree as it stood at hand-back: 0 problems; the base's 11382 files identical;
format.sh --check 177 conform. **Silicon (run_tests.py -j 1, the 52 new files): 52 passed, 0 failed** (S/il-analyst-v/sil.log).
The rejection cases need no prover.

## Must-fail cases: the failing row of each (the harness matches the set of failures exactly; all 28 are the row meant)
`f__wf` rows (a quantified read's framing is reported at the quantifier):
- division-by-zero, the second quantifier's or the obligation's divisor: `tie_other_slot`, `tie_other_leaf`,
  `tie_arrow_other_leaf` (fact b), `leaf_ghost_other` (two ghosts), `alias_other_leaf`, `alias_without_equality` (fact c,
  the `100 / q[0].m` of the requires), `keep_other_leaf`, `keep_owned`, `cell_keeps_no_owned_leaf` (fact d, the division of
  the `ensures`' quantifier; the positives `keep_leaf`, `cell_keeps_leaf` verify and hold the `post(s) == pre(s)` line).
- permission, "reads `x[i].m` without owning it": `cell_other_leaf`, `other_type_site`, `block_past`.
Method rows:
- check at the named `check`: `two_classes`, `cross_leaves`, `eight_sets`, `nested_steps`, `offset_argument`,
  `bool_pointer_leaves` (unguarded), `call_use_other_member`.
- postcondition at the return, the clause meant: `two_leaves_use` (result >= 0), `guard_reads_member` (the first return),
  `sum_leaves` (<= 150), `old_member_written`, `old_write_through_same` (the quantified `old`), `pointer_leaf_ensures`
  (the quantified `next != NULL`), `unindexed_result` (row 3 of 3: the quantified clause).
- precondition at the call, row 2 of 2 (the quantified clause): `call_establishes`.
- check: `unindexed_arrow` (the converse of p->x).
Text checks: `fqm_alias_*` require a line that relates p's and q's ghosts; `fqm_two_types_no_fact` requires none;
`fqm_other_type_site_fail` requires that no framing test of p's read names q's block.

## Not added
- A marked range giving no keep fact: not observable (a `requires` may not read a marked pointee, so no pre-state clause
  can constrain the ghost a keep fact would tie to).
- A keep twin for "another structure type" and facts across two types: the text check only (C states no such alias).

## For the orchestrator
1. **A failing `check` that Silicon does not finish (fails closed).** One clause bounding all 8 members of one element and
   `check(p[2].m7 <= 99)`: with 16 parallel verifiers no verdict in 200 s, twice (and over 7 min in run_tests); with 1
   verifier 15 s. The same method without the quantified clause: 10 s; with the clause cut to ONE trigger set: still over
   100 s, so the 8 sets are not the cause; the positive (`<= 100`) takes 7 s. I removed that pair from the self-test
   (`fqm_eight_sets` 2 x 4 carries the limit's positive and twin). The files: not kept; the case was one class of 8 `int`
   members over `reads_range(p, n)`, `n == 3`. Worth a note for the pages or a later look; not looked at further.
2. **test-mutator: `tests/memory/negative/forall_struct_reject_forms.c`, L39 (`two`) does not reach the 8-set limit.** With
   two read classes a `&&` whose left operand reads memory is refused first (0061 item 7; `encode.cpp` asks
   `forall_multi_class_why` before `forall_trigger_sets_ok`), with the same tag, so the expect line holds for another
   reason. A form that reaches the limit: `p[i].x + p[i].y + p[i].z <= p[i + 1].x + p[i + 1].y + p[i + 1].z`. For the same
   reason T-S's three-class `&&` shape is not writable from C: two classes need one comparison.
