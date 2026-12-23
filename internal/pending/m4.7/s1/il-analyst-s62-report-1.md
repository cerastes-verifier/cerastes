# il-analyst-s62 report 1: S62 (a), the dispatcher (record 0076 items 2, 5 to 8): PASSES

Outcome (plan S62 row (a)): all positives verify and every twin fails at its own row and only there. Items 2 and 5 to 8 build. [R]

## Method [R]
- Written as C with `int fp` in place of the pointer (conversion numbers as literals), a declared-only function for `fnptr_ext_k`, a bodied if-chain for `fnptr_call_k`; emitted by `build/cerastes verify --std=c23 --keep-vpr` with the `silicon_timeout` hook, so the dispatcher, its calls, the atoms, the amounts and the leak rows are cerastes's own emission.
- One hand edit: the range `requires` of every `fp` formal (an `int` here, `is_fn` with no bounds in the design) replaced by `requires true` (`s62/norange/`). Verdicts and error lines are identical with and without it (37 of 37).
- Silicon directly (record 0011 item 11), `s62/run.sh`; `s62/rows.py <dir/name>` maps each error through the `.vpr.map` to the C line.

## Results [R] (C sources `s62/a/*.c`, generator `s62/a/gen.py`, logs `s62/logs/`)
Positives, all `finished verification successfully`: `a_int` (K over int: two implementers, the trusted method, a caller with `fp != 0`), `a_ptr` (K2 owns `*p`, K3 reads `*p`, K4 consumes a heap block: the atoms pass through the dispatcher), `a_old` (type `ensures` over `cerastes_old`), `a_ptr_reads_impl` (a reading implementer under an owning type).

| Twin | Failing row (category) |
|---|---|
| implementer promises less (`a_int_weak_ens`, `a_ptr_weak_ens`, `a_old_down`) | the dispatcher's `ensures` at that branch (postcondition; `a_ptr_weak_ens` gives 2 entries, the two conjuncts on one line) |
| implementer does not give the cell back (`a_ptr_drops_atom`) | the dispatcher's return rows (permission) |
| implementer requires more (`a_int_strong_req`, `a_ptr_strong_req`) | the call in that branch (precondition) |
| implementer needs a permission the type does not give (`a_ptr_needs_perm`) | the call in that branch (permission) |
| implementer keeps a block the type consumes (`a_ptr_leak`) | the dispatcher's `forperm` row (leak) |
| caller without `fp != 0` (`a_int_no_nonnull`, `a_ptr_no_nonnull`) | the call's `fp != 0` assert (precondition today; the design's `null-dereference`) |
| `assert false` after each call, at each dispatcher entry, in each branch and before/after the trusted method (20 files) | that `check`, one error each |
| value after the call is only what the type says (`a_ptr_value_lost`) | that `check` |

**The advisor's program** (`a_target.c`, `a_decl.c`): a possible target `g` (static `n`, calls through the pointer, then `check(n == x)`).
- `a_target` / `a_decl`, today's emission (the trusted method / declared-only function does not carry `n`'s atom): **verifies**. This is the unsound reading the rule closes.
- `a_target_atom` / `a_decl_atom` (the atom carried, written as a file-scope `static` with explicit `owns(n)` on the trusted method, the dispatcher, the declared-only function and `g`, which is what an implicit atom emits): **fails at the `check` only**.

Times (3 runs each, seconds wall): a_int 4.3/4.2/4.8; a_ptr 6.6/7.1/7.2; a_target 4.8/5.2/5.2; a_target_atom 5.1/5.4/5.7; a_decl 4.7/5.0/4.8; a_decl_atom 4.7/5.3/4.0. Slowest of the 37 single runs: a_ptr positive 16.6 and drops_atom 16.7 on the first batch.

## What the lowering must emit that it does not today (Part A, X)
1. A synthesized `vir::Function` `fnptr_call_<k>`: K's clauses, then `fp != NULL` as **its own** `requires` entry with its own `meta` (a clause folded into K's conjunction would not get its own row or category); K's `ensures`; the if-chain body; an empty `decreases`; ghost `amt_*` formals from K's atoms (existing machinery, nothing new).
2. The function-pointer formal: `Int` with **no** range `requires` (and no range row at calls or returns).
3. A bodiless trusted `fnptr_ext_<k>`: K's contract, the pointer as an extra formal, `decreases _`, the trusted-contract tag with its reason.
4. The category override (`function-type`) on **every** row lowered inside a branch: the twins above reach precondition, permission, postcondition and leak rows; positions must be the implementer's first conversion, since the dispatcher's own source lines do not exist.
5. Conversion sites: the number literal. Calls: `call fnptr_call_<k>(args, fp)`.
6. Part X: the implicit atoms of possible targets on `fnptr_ext_<k>`, the dispatcher and each declared-only function that mentions a pointer to K (marked edges, so callers of the dispatcher get the atoms transitively).

## Fixtures for the test-mutator
`s62/fixtures/s62_a_*.vpr` (37: 6 verifying — `int`, `ptr`, `old`, `ptr_reads_impl`, `target_unframed`, `decl_unframed` — and 31 `_fail`); each `_fail` file's error `.vpr` line(s) are in `s62/fixtures.txt` (**before** any `// expect:` header is added: shift by the header's lines). `.vpr.map` files are not copied (`s62/norange/`). Twin pairing: each `*_fail` pairs with `s62_a_int`, `s62_a_ptr`, `s62_a_old`, or the `_unframed` file by its stem.

No file of `src/`, `tests/` or `scripts/` touched; no run of `run_tests.py`; `pgrep -c java` 0 at the end of each batch; `s62/logs/tmp.*` removed.
