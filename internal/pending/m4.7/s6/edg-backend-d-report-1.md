# edg-backend-d report 1, M4.7 session 6: Part A after its audit (2026-12-24)

**Outcome: items 1 and 2 are done in `a2-dev` and built there; item 3 is the two sentences below; item 4 went to il-analyst-c (your message) and is not in the patch. Pure-read Viper is unchanged, and no rejection text of the tree changes.**

## Patches (`git -C a2-dev diff`, both apply to W's current tree, checked with `git apply --check`) [R]
- `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/part-a2.patch` (all: `src/backend/encode.cpp`, `internal/encoding.md`).
- Separate: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/edg-backend-d/part-a2-item1.patch`, `part-a2-item2.patch`, `part-a2-docs.patch` (the encoding.md line covers both items).

## Item 1: a default argument is no pure read
- Identification: `ops[i]->generated_default_arg` (`il_def.h:14982`, the copy of the parameter's default that one call holds; `call_arguments` already reads the same flag for 0012 item 6). `pure_argument_local` leaves such an operand alone, so the rows judge it as before item 20. The encoder's refusal for it is the old text (record 0069 item 4), not the new "pure read" one [R].
- Before/after (`audit-a/p/g_default.cpp`, C++20): a1 accepts it; now exit 2 at L23, the same message as before Part A (binary `s2`) [R]. `edg-backend-d/p/d_args.cpp`: six default arguments that read a global are refused, messages identical to `s2`; `d_args_old.cpp` (defaults `3`, `sizeof(int)`, an enumerator, `nullptr`) emits Viper identical to `s2`'s (675 lines) [R]. `-1` and `1 + 2` as defaults are refused by `check.cpp`, as in `s2` [R].
- Unchanged and as before Part A: that refusal stands at the default argument in the callee's declaration, with no note at the call [R]. A default that is a link `v->m` is read by item 11 (older than Part A): not probed.

## Item 2: a converted result stored through a member
- `link_store_of_call` now looks through `Convert`, `ReportAt`, `BoolToInt` and `ToBool`, so such a store gets the encoder's own refusal and drops its locals.
- `a_store_bool.c` (C23, C++20): before, two `check.cpp` messages, the second "use of a variable that is not declared here"; now one, the encoder's [R].
- **One text change you should know:** the same store with a plain argument (`a_store_bool3.c`, `b->count = cell_flag(c, i);`) had `check.cpp`'s one message and now has the encoder's one (same tag, same line). No test of the tree has that form (no text changed) [R].
- Other ways out [R, read]: declaration, expression statement and return clear `pending_decls` on every failure path; `fold`/`unfold` flushes; a converted result into an address-taken local is flushed before `instance_result_local`. There was no guard: `statement()` now calls `statement_by_kind()` and, if `pending_decls` is not empty afterwards, drops it and reports an internal error (exit 3) when the statement reported nothing. No program is known to reach it, so no test can.

## Item 3: the order of the unfold (not changed), for the record
The `unfold`s that `insert_unfolds` adds for a statement all stand before the first local the reader makes for it, those that only the call needs included: an item 11 link needs that, since `t->left` is read through the node, and an item 17 copy reads a local's own cell and no node, so the order makes no difference to it. A pure read is therefore read after the call's `unfold`s, so it can read a node that the call's `unfold` opened where the hand-written program (the local before the statement) reports `permission`: it accepts a missing proof step, and is sound because the inserted `unfold` is guarded, exchanges a predicate the function holds for its body and has no effect before the call [the order: R, `k_alias2.c`'s Viper; the soundness: I, audit A item 1].

## Proof [R]
- Pairs (`edg-backend/sA/cmp.sh`, C23 and C++20, `edg-backend-d/pairs.sh`): 38 same, the 4 known differences, and all 84 `.vpr` per mode byte-identical between a1 and this build.
- Rejection texts, all 5834 rejection runs of the tree, a1 against this build (`edg-backend-d/rej.sh`, `rej2.sh`, `cmpt.py`): identical after normalizing tree paths. 30 `string_src_*` runs needed each binary over its own tree (`fix30.sh`); identical too.
- `scripts/format.sh --check` in `a2-dev`: 156 files conform. Build: no warning.

## Not run
`run_tests.py`, the lint, the VIR self-test, `check.sh`, any Silicon run of my own probes (the rejection runs that now verify, from Part A, ran as `rejections.py` does, under `memrun`).

## For test-mutator (not written)
A `.cpp` must-fail with a global default beside an instance and its must-verify twin with a constant default plus an explicit pure read; a must-fail `b->count = cell_flag(c, i + 1);` (invariant 2 for item 2).
