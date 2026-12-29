# edg-backend-2, report 1 (M4.5e3 session 5, phase B)

S = W/build/m4.5e3/s5, A = S/a1-wt.

## Stands
1. Side worktree A (155d4237e9, live build).
2. The encoder's gate in A/src/backend/encode.cpp; part.diff S/edg-backend-2/part.diff (encode.cpp + internal/encoding.md, 416 lines; `git apply --check` passes on W at 27a4e52605).
   - `forall_argument_ok`, in order: `cerastes_old`; no memory read: accepted as before; pointer; position (`member_argument_position`); node kinds (positive list, no `PtrDiff`,
     as check.cpp); read-only object; loaded pointer (question 1987: `unloaded_address`, positive list, same shapes as check.cpp's `own_address`).
   - After `forall_body_ok`: `indexes_or_olds_argument`.  Message text `argument_text` with parentheses round a `Binary` operand.
   - Loaded-pointer refusal names the way out by site: contract "make the count a parameter and state its value beside the quantifier, `n == s->hdr->len`"; code "copy the count into a local variable".
     Both ways out reach the lowering; the contract one verified by Silicon (way_contract.c, `s->hdr->len` in requires and ensures).
   - The stale "M4.5e1e2" text at the member-array refusal re-worded.
3. internal/encoding.md: count from memory by mode, and the sentences that said an argument reads no memory.
- S/edg-backend/gates.md: the `*s->q` line removed, section 7 added.
- S/edg-backend-2/gate.py is stale (two texts were mended in encode.cpp directly): part.diff is the source.

## Snapshot for Audit C
`SNAPSHOT c1 f342c6c4a577916dcf3a1d84ed884875a4330999 parent 27a4e52605 worktree S/c1-wt frozen S/frozen/c1`; ref refs/tmp/e3-c1; 45 files, only ours (encode, check, lower, vir, self-test, lint
and its tests and testdata, tests/, encoding.md).  Env: S/c1-wt/build/env.sh.  SHA256SUMS OK.  Base for the auditor: W/build/m4.5e3/s4/frozen/m3.  S/tools/snapx.sh now points at A.

## Run and seen
- A builds -Werror; clang-format 23.1.3 --dry-run of encode.cpp clean (after one layout fix).
- Probes through the hook (S/edg-backend-2/probes, new.out, new2.out; C and C++): every refusal of the gate fires at its line; the accepted reads reach the lowering.  Phase A's 134 probe files,
  frozen m3 against A (cmp/old.out, new.out): 59 identical; the rest were refused by the old gate and are now accepted or refused by a named rule.
- Rejection texts of the runs of tests holding `cerastes_forall` (rejsample.py): 303 byte-identical to m3-v0, 6 differ (const_stat_struct_reject_quantifier, forall_reject_base_loaded,
  forall_reject_old_argument, both modes: text only, approved); 12 have no m3-v0 file: 6 are this part's new tests, 6 (forall_member_reject*) compared with the frozen m3 directly: same.
  reject_pure_forall_argument_reads_memory is byte-identical (its refusal is 0062 item 7's, not the gate's), though common.md lists it as "text only".
- The mutators' first drafts: rejection files 26/26 expected lines in both modes.  Silicon (memrun, one at a time): check, loop drafts verify; check_wrong's five errors as expected;
  unframed_wrong and post_wrong showed extra rows (contracts with no bound on the count; `(void)n` without an atom gives `lifetime` on HEAD too).  Those two files were changed since; the new ones were NOT run by me.
- `forall(nn, a, s->top - (n + 1))` read under gdb at Builder::forall: no user message of the probes prints it (the precondition row does not quote the quantifier).
- Not run: V-0 of the emitted Viper (regeneration), the self-test with my gate, the lint, check.sh.  Those are the assembled tree's proofs (item 4).
- counsel: 0 calls.

## Next (item 4, on your message)
S/tools/joinJ.sh <J> in W, cmpbase.sh, BASE READY; then the three part.diffs, the build, the proofs.
