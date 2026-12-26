# test-mutator-b, report 1: Part G1's tests are green on frozen g1a; the four flips are applied; Audit G1's items are done

## Outcome
[R] 100 files (`const_stat_*` 27 positives + 67 negatives, `const_obj_local_ended*` 4, the two doc examples): **306 passed, 0 failed**, both modes, native-ok clang 55 / GCC 55
(`test-mutator-b/run_g1_final.log`; after it no test file changed). 192 verifier runs, **none over 60 s**, slowest 7.0 s in that run, 12.6 s in any run; per-run times in `test-mutator-b/times-final.tsv`.
`--check-headers` 14460 of 14460; `check_doc_examples.py` 0 problems. All on the frozen g1a binary (`test-mutator-b/run_g1.sh`: $W's harness, ENV_SH = g1a-wt's).

## Corrections after the first run (9 of 243 results red, all test faults) [R]
No predicted category or line was wrong. Each file corrected once:
| File | Why red | Change |
|---|---|---|
| `const_stat_scalar_types.c` | #550-D, `u` read only by a check (C++) | returns through `*u` |
| `negative/const_stat_fn_pointer_wrong.c` | #550-D `pf` | calls `(*pf)(dec(1))` |
| `negative/const_stat_scalar_loop_local_pointer.c` | #550-D `p` | `return *p - *p;` |
| `negative/const_stat_scalar_loop_two_wrong.c` | #550-D `p`, `q` | the return reads both |
| doc `memory/const_static{,_error}.c` | C++ refuses `?:` on a `const` lvalue (decision 0012, refusal text present at 9e83b3fe0d); behind it #550-D `seen` | the clamp branches, its `ensures` is `(x < *bound ? r == x : r == *bound)`, `return high - *seen;`; the error example's line is now **L23** (was L20) |

## Contracts that run [R]
`run_contracts.py --sweep` at levels 1 and 2 over the new verified files with a `main`: **0 stopped or different** (23 programs). Not comparisons: at level 2 about half do not build (`a value parameter used
in a postcondition must be const`); `const_stat_scalar_header.c` has no base build (`measure` is declared, never defined, by design); C-only files are not swept (C++20 mode only).

## Flips (question 1526 "A", state log 18:35Z) [R]
Deleted in the working tree (no `git rm`), program kept unchanged, each with a new `error` twin: `reject_address_of_const_global.c` -> `const_stat_scalar_address.c`; `static_local_const.c` ->
`const_stat_scalar_local_name.c`; `fnptr_cell_reject_const_global.c` -> `const_stat_fn_global.c`; `fnptr_cell_reject_const_static_local.c` -> `const_stat_fn_static_local.c`. No new positive was already the same program.
No `twin:` line or script named them. **For you:** `internal/decisions/0041-globals-and-static-locals.md` item 14 (about line 291) still says `reject_address_of_const_global.c` is kept rejected.
`fnptr_cell_reject_const_struct_global.c` is untouched (Commit 4).

## Audit G1
- Should-fix 2: the four "Pins:" lines of `const_stat_scalar_reject_{bodyless,lemma,main_contract,quantifier}.c` now say "the address of a cell" (diagnostic read again: it is so). Added
  `negative/const_stat_fn_reject_{bodyless,fntype,main_contract,old}.c` (the read-only rule; `old` is `unsupported_expression`).
- Note 4 (`y05`): `const_stat_fn_deref_contract.c` (C only, verified) with `_wrong.c` (postcondition), and `negative/const_stat_fn_reject_deref_contract.cpp` (C++ rejected). The page must not say every `*&K` in a contract is refused.
- G2 drafts: `test-mutator-b/drafts-g2/const_stat_scalar_either_{loop,body,result}.c` and `negative/*_wrong.c` (each wrong claim is false at run time). Compile clean natively. [R] On g1a all six end in the tool failure the audit
  describes, both modes; their expected outcomes (`verified`, `error check`) are **not confirmed** until il-analyst-l-b's fix.

## Which test notices the loss of each row of a scalar's group [R]
Method: the emitted Viper of each test edited by row kind and position (`test-mutator-b/group_mutants{.py,.sh,2.sh}`, logs `group_mutants{,2}.log`), Silicon run, reports compared through the map. "Noticed" = the reports
change; for many rows the change is a tool failure, not an accepted wrong program. These are edits of Viper text, not of the encoder. Names without `const_stat_`.
| Row | value perm | flag perm | flag | value | liveness |
|---|---|---|---|---|---|
| `program_start` | every test | every test | `scalar_read_wrong` | `scalar_reads_param_wrong` | `scalar_reads_param_wrong` |
| holder `requires` | `scalar_keep` | `scalar_keep` | `scalar_keep` | `scalar_keep` | `scalar_keep` |
| holder `ensures` | `scalar_keep` | `scalar_keep` | `scalar_twice_wrong` | `scalar_twice_wrong` | `scalar_chain_wrong` |
| loop invariant | `scalar_loop_store` | `scalar_loop_store` | `scalar_loop_one_wrong` | `scalar_loop_one_wrong` | **`scalar_loop_call_wrong` (new)** |
| `assert` at `return` | none alone | none alone | - | - | **`scalar_keep_live` (new)** |
| `assert` before a call | none alone | none alone | - | - | **`scalar_keep_live_then_call` (new)** |
- "None alone": a `reads` lend takes value, flag and liveness shares together and all three rows report the same `permission` at the same line, so no C program keeps one of the two permissions only. Dropping all
  three rows at a `return` is noticed by `scalar_keep`, `scalar_keep_live`; before a call by `scalar_keep_then_call`, `scalar_keep_live_then_call`.
- Share `write` for value and flag (every row): `scalar_store`, `scalar_store_static_local`, `scalar_loop_store`, `fn_pointer_store` notice.
- Share `write` for the **liveness** (every row): **no test** (28 tried): nothing a scalar block allows needs `write` liveness. The lint rejects it (probe `test-mutator-b/lintprobe`: clean exit 0, mutant exit 1, 7 problems).
New for this table: `const_stat_scalar_live_param.c` with `negative/const_stat_scalar_keep_live{,_then_call}.c` (a callee whose only atom is `cerastes_live` keeps the liveness share alone), and
`const_stat_scalar_loop_call.c` with `_wrong.c` (no G1 loop had a call in its body, and a read through a pointer asks no liveness). All green on the first run; written after probes, and their comments say so.

## `viper_mutate.py` (default check rows) over the new must-fail twins [R]
262 mutants: 79 killed, **183 survivors**, 0 invalid; the four freeze classes leave none (`vmutate.log`, `vmutate.jsonl`, `classify.py`). No survivor needs a further twin:
- 94 name a block. Exit and pre-call `assert`s of value and flag (mutual redundancy above; `amount-raised` only strengthens an obligation, so it can accept nothing wrong). The rest are the ordinary read and lend rows
  (non-null, bounds, range, permission, flag), trivially true of a block's one cell; they are the rows every memory access has, not new in Part G1.
- 89 name no block: the same ordinary rows through locals, loop invariant and measure rows, and scope-exit `exhale`s of locals: none is Part G1's.

## Found, not fixed (for you)
1. [R] **A callee that keeps a share inside a loop ends exit 3** (`cerastes bug: ... Loop invariant acc(lvloc(GB_K__0()).lv, write / 2) might not be preserved`), for a G1 scalar (`probe/loop_keep_{live,reads}.c`)
   and on the **base** for a `const` array (`probe/arr_loop_keep_{live,reads}.c`). Fails closed; not new. A test cannot expect exit 3: a limit to list (M8), no twin possible.
2. [R] `&K` is accepted for a parameter whose only atom is `cerastes_live`; record 0078 item 4 says "a `reads` atom or none". It is held to the same give-back. The record or page may want the word.

## Processes, counsel
Nothing of mine is running. counsel calls: none. At most 3 Silicon runs at a time, all through `memrun`. No file under `src/`, `internal/` or `doc/modules/ROOT/pages/` touched; `viper_mutate.py` unchanged.
