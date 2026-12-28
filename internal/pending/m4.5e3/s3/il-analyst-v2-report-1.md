# il-analyst-v2 report 1 (M4.5e3 session 3, Part A2: the checker gate and its self-test cases)

No commit, no counsel call, nothing unsound seen. W = the worktree, D = W/build/m4.5e3/s3/il-analyst-v2.

## src/vir/check.cpp, `old_in_invariant` (the only function edited; vir.h, vir.cpp unchanged)
Accepts `Old(Deref(MemberAddr*(ElemAddr(ForallArg, Bound))))` in a quantified loop invariant where: the ForallArg is this quantifier's, the index exactly its bound
variable; `forall_member_read` holds (no pure function or predicate, structure as in F1a/F1b, leaf of the read's type, not a structure or array); the leaf is no
pointer; the argument is a pointer parameter's copy, not address-taken, not in `assigned_params`, with a range over structures on it in `requires`
(`holds_struct_range_on`; an offset range counts).
Refusals: pointer leaf, its own text ("`cerastes_old` of a pointer member under a quantifier ..."); another index, `p->m`, a structure or array member:
"`old` outside an `ensures`"; a root that fails the test: today's "reads the entry value through" text. The scalar `old(a[k])` path has the same conditions and texts.

## Cases (src/viper/selftest_cases110.inc, at the end of define_fqm_code_cases)
- 22 lowering cases fqm_old_*: keep (with the same clause in ensures); keep_written, _alias, _leaves; entry; current_claim; sibling, sibling_nofact; nested,
  nested_written; bool, bool_written; two_types, _written, _outside; offset, offset_outside; identity; alone, alone_past (permission), initialized,
  uninitialized (the last two pairs are the ones from il-analyst-l2's probes; `ref_to_uninit` parameter; the checker lets it through, the row reports it).
- 11 rejection cases fqm_rej_old_*: assigned, address_taken, local_array, local_pointer, no_range, offset_argument, index_constant, arrow, pointer_leaf,
  whole_member, array_member. (`k + 1` is Commit 3's re-pointed case.)

## Re-pointing (the orchestrator's message)
`fqm_rej_loop_old_member` (in no commit; A2 accepts its program) -> `fqm_rej_loop_old_member_next` with `old(p[j + 1].x)`; its former program is `fqm_old_identity`.
Exact text: D's state file (../il-analyst-v2-state.md).

## Patches
- D/c3-repoint.patch: the re-pointing alone; applies to b1 (fc6b3a5aa2). Proof: b1's check.cpp + b1's cases with it, built privately in D/c3build:
  5918 lowering / 1849 rejections, 0 problems; base 11734 files 0 differ.
- D/a2.patch: A2's check.cpp and fqm_old_* cases; applies on b1 + c3-repoint (checked: reproduces W byte for byte), and `patch --dry-run` passes on b1 alone.

## Proofs (W/build, with il-analyst-l2's lower.cpp and edg-backend2's encode.cpp as they stood)
- -Werror build ok; format.sh --check: 179 files conform.
- Self-test without prover: 5940 lowering / 1860 rejections, 0 problems (Commit 4's floors; check.sh is edg-backend2's). Base: 11734 files, 0 differ.
- Silicon, -j 1 under memrun: all 22 fqm_old_* in one final run, 22 passed, 0 failed (D/sil5.log).
- NOT run by me: the regeneration of the quantifier tests against S/base (check.cpp emits nothing; il-analyst-l2 reports 0 differ with the three gates),
  the lint over the new cases (lint-owner's rule (d)), mutants of the gate.

## Expectations of my new cases corrected after a run, each row read
| case | first written | now | why |
|---|---|---|---|
| offset_outside, two_types_outside | permission x2 | x4 | the current read and the entry read each have a row, at entry and at the end of the body |
| alone_past | permission x2 + invariant-entry | permission x2 | an entry value no range holds is the dummy 0 in the text, so `>= 0` holds; the two framing rows fail, so nothing verifies |
| uninitialized | uninitialized x2 | 4 rows, the first fails | the clause reads the value twice; Silicon goes on knowing a failed assertion |
| two_types* | range amounts 0, 0 | 0, 1 | program error (check_program: atoms not numbered) |

## Lapses
- One Silicon run of mine started while mutator-reach's runner (-j 2) was running (at most 3 verifier runs, under a minute or two); I stopped mine and reran later.
- `cerastes-vir-selftest --help` wrote its cases into a directory `W/--help`; I removed it at once (it was that command's own output).
