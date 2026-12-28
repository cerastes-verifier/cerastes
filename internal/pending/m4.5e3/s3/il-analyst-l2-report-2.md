# il-analyst-l2 report 2 (M4.5e3 session 3): Part A2 in the lowering

W = the worktree, S = W/build/m4.5e3/s3, D = S/il-analyst-l2. Only `W/src/vir/lower.cpp` is mine. No counsel call. Nothing unsound found. Audit B had no report file at 15:45 EST.

## State
A2 is applied in W and built (-Werror); format check: 179 files conform. Patch: D/a2.patch = `git diff fc6b3a5aa2 -- src/vir/lower.cpp` (b1's lower.cpp was equal to mine at apply time); `git apply -R --check` passes, so it can be taken out.

## Built
- `old_in_invariant`: accepts member steps over `ElemAddr(ForallArg, Bound)`; a pointer member and every other shape is an internal error.
- `fq_loop_read`: the entry read of a non-pointer leaf goes to `inv_entry_read` with `st`, `leaf`.
- `entry_range_places(sfx, st)`: for a leaf, the `requires` range atoms of the formals over `st`, tested on the element's slot. No cell atom, block, array part or global (a false alarm there, as for scalars).
- `inv_entry_read`: value and flag on the leaf receiver inside unlabeled `old`; one framing row against those places.
- New beyond the draft: `entry_root`, an internal error for an entry read whose root is not a parameter that is never assigned and never address-taken (scalar and member). A third line behind the encoder and check.cpp.

## Proofs
- Self-test with il-analyst-v2's cases as they stood at 15:43: 5936 lowering / 1860 rejections, 0 problems; base 11734 files 0 differ.
- Quantifier tests and examples regenerated (771 files, no prover), with encoder's and checker's gates in: against S/base/vpr 1434 files 0 differ. Against frozen/b1's binaries 1508 files 0 differ (b1 cannot write 17 vlibc fixtures from here: their path is tied to b1-wt).

## mutator-f1b's drafts, both modes, with all three gates (15:34)
- forall_struct_old_loop.c: verified, native-ok with clang and GCC (run_tests).
- _wrong.c: exactly invariant-preserved L33, L47, L61, L75 and invariant-entry L89.
- _reject.c: rejected L47, L60, L73, L86; _reject_roots.c: rejected L17, L22.
- The three negatives were run by hand (lines read by eye): their `twin:` names a file that is not in tests/ yet, so run_tests refuses the header until they are landed.

## Probes of my own (D/a2/, c23)
- A leaf read only under `old`, body overwrites it: verified; claiming more than the `requires` gives: `invariant-entry`.
- `old(p[k].y)` over n + 1 elements: `permission`, "which no range of the function's `requires` owns".
- `must_init` parameter, entry value of a member never given: `uninitialized`, "which the function's `requires` does not initialize".
These two (past the range, uninitialized entry) were not in the briefing's case list; a test pair each is worth having.

## For you
- il-analyst-v2's state (15:35) asks about a flip of `fqm_rej_loop_old_member`. That case was still in the file at 15:44 and the 15:43 self-test reported 0 problems; settle it with v2.
