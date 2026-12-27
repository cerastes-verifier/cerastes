# edg-backend-b, report 1 (S15 session 1, Part L)

**Outcome.** Part L stands in the encoder; with il-analyst-l-b's lowering a frozen local verifies, and `cl.c` gives `cl_frozen.vpr` plus record 0078 item 2's `internal` rows and the array exit's exact row
[R: diff of the pinned text]. Frozen binary with encoder and lowering: `frozen/partl/` (16:08Z); `edg-backend-b-ready.md` points at it. `format.sh --check`: 166 files conform. No commit. The proofs
(part 3) are not started: **a fresh instance should take them** (context).

## Files
- `src/backend/encode.cpp` (+175/-32), `internal/encoding.md` (a section "`const` objects").
- `$S/tools/unfreeze.py`, `unfreeze_test.py` (0 failures), `unfreeze-real/` (a real pair: blanked `const` / as written; its map names `edg-backend-b/pairs/src/sw2.c`: keep that file), `tools/README`.
- `$S/t-f-l.md`, `edg-backend-b-ready.md`, this report, the state file.

## Where a `const` local becomes a cell, and what happens (default deny) [R; encode.cpp lines of the tree now]
| Path | What |
|---|---|
| `declaration()`, 42538 to 42610 (`mark_address_taken` 42555) | `mark_frozen` 42561 for `is_const_object` or `is_const_array_object`; freeze placed 42607 (initialized at once) or by `init_statement` 44814 (`place_freeze` 19450; an initializer that writes nothing ends at the `Decl`, 42570 / 19460); none found: `unsupported_declaration` |
| parameters: struct copy (10375) and address-taken (`encode_body` 48320, S14's function: only the agreed branch removed) | `mark_frozen` 10382 in `function_of`, by the definition's own variable, not for lemma or `pure`; `main`'s parameters go the same way and through the generic copy-in (probe `probe/main_const.c`: two freezes, exits at `write / 2`; the entry's lowering has no path of its own) |
| switch body | a later label behind a frozen declaration: refused 47588 (initialized ones keep the older text) |
| compound literals (33424, 33567) | `const`-qualified: array refused, `&` refused, lvalue use (array member decay) refused; a value read `(const struct S){1}.x` makes no cell [R: `rej/lit_val.vpr`] |
| function-pointer dispatcher's struct parameters (30869) | no body, not frozen; a `const` struct parameter of a function TYPE stays refused |
| ghost and lemma locals (40398, 40967) | never cells (a qualified lemma local is refused) |
| `static` locals | blocks of the program, not cells (returned before) |
| hidden locals (`init_i`, `copy_i`, call and instance results) | never address-taken; VIR types carry no `const` |
A `&k` only in a contract or `check` does not flag the variable: refused as before ("where the code never takes it").

## For the orchestrator (decisions / to record)
1. **Newly refused form (STOP class):** a `const` `owning` local whose address is taken, `CERASTES_OWNING int *const p = malloc(..); int *const *pp = &p; free(p);` **verifies at the base** [R: `frozen/base`,
   `rej/owning.c`] and is now `unsupported_declaration` (encode.cpp 42528). Why: `frozen_rules` refuses a frozen owning local, and unfrozen it would be a `const` object at `write` after Commit 2. No test or doc
   example declares a `const` owning local [R: grep]. I would keep the refusal, pin it (M8) and record it in item 9; the other way is a freeze of an owning cell (check.cpp, lowering, lint).
2. **A `const` struct passed by value is folded by the front end** (C; a constant initializer): the call gets the initializer's literal values, no read of the cells (`f_sum__1(1, 2, 97, 98, 0, null, 1, ..)`)
   [R: `fold/fold.vpr`; `direct` and `copied` verify their exact values]. Sound by the freeze (the value cannot differ from the initializer; the own initializer is refused), but new in reach (const structs
   were refused) and not named by the record: for Audit L.
3. **`const` struct gate, one step beyond your ruling:** a `ref_to_uninit` member is refused with the `owning` one (fail closed).
4. **`--strict-init`:** a `const` structure without an initializer now needs `CERASTES_UNINIT`, like a `const` array (before this, it was refused outright).
5. `src/driver/verify_main.cpp` near 586 (S14's directory, not edited): its sentence "a declaration without one may be jumped past, 0019 item 6" should add "(not a `const` local that is a cell: record 0078
   item 2 refuses a `goto` or a `case` over it)".
6. `cl.vpr` is untracked at the worktree root (written 15:59Z from `il-analyst-l-b/cl/cl.c`, per its map): not mine, not removed.
7. The watchdog my predecessor started (pid 1379958) is still running: stop at the close.

## Checks and their limits
- T-F (`t-f-l.md`), re-run with `frozen/partl` on the originals from `HEAD`: unchanged outcomes, both modes.
- Probes (`probe/`, `rej/`, `split/`): every expected local frozen and placed (debug print, removed); goto, switch, own-initializer, leaf, result, function-type refusals give their texts.
- `unfreeze.py` over six real pairs (blanked / as written): all explained. It does **not** see a local whose only edge freeze is missing (no difference from the base text): that is `lint_freezes`' to check.
- Timing, not resolved: `split/calls.c` (by-value structs with array members) did not finish in 150 s, and the same program without `const` did not finish in 280 s (load average 43 to 61); `split/arrays.c` took 109 s.
  Not shown to be the freeze's; no comparison finished.
- Not run: `run_tests.py`, the self-test, regeneration (part 3; il-analyst-l-b ran the self-test).

counsel calls: none.
