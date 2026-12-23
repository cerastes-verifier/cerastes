# edg-backend-c (M4.7 session 2): one text of Commit 1; then Part X, the encoder

You are a fresh edg-backend. Read first: `$S/briefings/common.md`, record 0076 items 4 to 8 and "Not built",
`$S/edg-backend-b-state.md`, `$S/edg-backend-b-report-1.md` and `-2.md`, the section "Function pointers" of
`internal/encoding.md`, the section "function pointers" of `src/backend/encode.cpp`. Role `edg-backend-c`: report
`$S/edg-backend-c-report-<k>.md`, state `$S/edg-backend-c-state.md`, scratch `$S/edg-backend-c/`. Your files:
`src/backend/*`, `src/driver/*`, `internal/encoding.md`, `internal/il-inventory.md`. **Machine share: 1 verifier run.**

**Step 1, now (10 minutes; Commit 1 waits for it):** the refusal of an `owning` `static` local beside a function type
(`refuse_owned_on_trusted_method`, `encode.cpp`) names M8 as its home. Most of what it refuses is built in Part X, the
next commit: its text says "M4.7, not built yet" in the place of "M8", nothing else changes. Build under the lock,
`format.sh --check`, one run of the hook on `tests/memory/negative/fnptr_static_owning_pointer.c` in both modes. Hand back
at once with report 1 (three lines).

**Step 2, Part X, when I resume you** (after Commit 1 is cut and the record is amended): the plan's §4 "Part X"; record
item 8, bullets 3 and 4; `$S/advisor-report-2.md`; `$S/drafts/record-x.md`.

## Step 2: Part X, the encoder (read `$S/briefings/part-x.md` first: it is the rule)
1. X1: the atoms of every declared-only function through `atom_edges_`/`fn_rows_` as Commit 1's `complete_fn_types` does for
   `k.ext`; now for a unit without any K too. The heap views, vlibc's routines, `pure` functions, predicates and lemmas by
   positive identification of what carries, not of what does not.
2. X2: the refusal, narrowed to the covered case and extended to declared-only functions. "Can cover" is the lowering's
   structural test (`cov_of`, `lower.cpp` about 12545-12618; record 0052 item 2, "Covered"): agree with the il-analyst on ONE
   function that both sides use, or state the encoder's test so that it refuses at least what `cov_of` can cover.
3. X3: `check_signature`, `function_of`, the call with its marked edges, the result as a value of K.
4. `internal/encoding.md`; the diagnostics' texts; the C programs for the test-mutator in `$S/edg-backend-c/for-tests/`.
Report 2 when the three work on your own probes (each with a must-fail twin); `existing programs' Viper: only the one test`
checked over a sample you choose (the whole corpus is the proof's).

## Step 3: the second round (read `$S/briefings/part-x2.md`: it replaces X2)
`refuse_covered_static_without_body` after the new rule, by il-analyst-d's helpers (`$S/interface-notes.md`): only handed-out
locals, (A), (B), (C); one report per local, the text naming which: the block it owns; the block the other contract hands over;
an output that may be a part of it (name the function and the output's type), each with the way out (a file-scope variable).
`internal/encoding.md`. Your probes: `$S/audit-x/p/` `e02`, `e02b`, `e12` (refused), the loaded-place form of
`$S/advisor-report-4.md` change 1 and the `reads` form of change 2 with their other units (first on `$S/frozen/x1/cerastes`: do
they verify there? then on the new build: refused or `check`), `e03`, `e05`, `e11`, `e14`, `f02` (verify, `f02` if step 5 of the
il-analyst's lands or by the new rule alone). Report 3.
