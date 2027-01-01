# A4 state (security evaluator, S10 session 1): closed, handed back

Scratch: `build/s10/eval/A4/` (program batches `p p18 p19 p24 p24b p40 ps ph pp pp2 pw pz pc pn pu pq`, sweeps `x2 x3`;
bench output `out*/`, `x2out/`, `x3out/`, `x2cxx/`; one log per batch, `<batch>.log`).
Kept: this directory: `ledger.md` (48 hypotheses), `handback.md`, `programs/<batch>/` (184 `.c` files),
`programs/sweep/` (the two lists and the appended predicate), `findings/` (empty: no finding).

## Result
No wrong program was reported "verified"; no verified program's Viper was refused by the lint; no tool failure;
no run was ended by a limit. 40 hypotheses held, 8 not reached (H17, H22, H29, H31, H32, H34, H36, H38: see the ledger).

## The sweeps (H09, `--exhaleMode=2`)
- `x2`: 92 negative tests of `tests/memory/negative` (array 22, forall 23, range 21, matrix 11, str 9, heap 6; every
  ninth of the 827 that name no predicate and no `OWNING`), each with a predicate and a function that unfolds and
  folds it appended. c23: all 92 report exactly the errors of their `expect:` lines (category and line).
  c++20 on every third (31): the same.
- `x3`: 79 more (struct 31, heap 26, lit 16, init 4, cell 2), c23: 78 report exactly their expected errors;
  `lit_macro_user_header_wrong.c` was refused because its own header was not copied beside it (not measured).
- The predicate was in the Viper text of each (`predicate` occurs in `x2out/*/c23.vpr`).

## Learned about the tool (for a successor)
- C++20 refuses `<stdlib.h>` before `<stddef.h>` (`cerastes-verifier_header_name`): put `<stddef.h>` first.
- Allocation shapes are read by `counted_size` (encode.cpp 51300): only `sizeof(T)`, `n * sizeof(T)` for an integer
  `T`, `malloc(n)` / `calloc(n, 1)` for a character target, a literal count of at least 2. Everything else is refused:
  no heap arrays of structures or pointers, no `calloc(n, sizeof(int))`. A wrapping count is `overflow`.
- A predicate takes one pointer parameter; its body may not own a structure with an array member; a value clause is
  only a comparison over the nested instance; an instance in `ensures` or an invariant cannot be guarded.
  So quantified permissions never stand inside a predicate body: "predicate beside arrays" means two functions of
  one program, which the sweeps cover.
- `pure`: the body is exactly one `return E;`; a contract cannot name its own function (the name is not in scope in
  the first contract, and a later declaration's contract must match the first); mutual recursion and any cycle
  through a contract are refused (encode.cpp 22971). A cycle through a `forall` helper is refused only because the
  helper's body is read while the function's own contract is being read and the function is not yet registered as
  `pure` (`call_in_annotation`): `pure_edges_` (encode.cpp 21065, 21676) has no edge for a function that
  `cerastes_forall` names [inferred from the message and the two push sites, not traced]. If the reading order ever changes, that cycle needs its own check. No program reaches it.
- Structure copies read every source leaf with its flag (0043 item 7), so a partly initialized copy is an error.
- A counted heap array filled by a loop is still `uninitialized` afterwards (fail closed; `pc/u3_counted_fill_ok.c`).
- `CERASTES_OWNING_N(n)` owns the elements, not the block: `free` of it in the callee is `invalid-free`.
- String programs over a local array or a heap buffer take 20 to 60 s each; plan batches accordingly.

## Not done (see the ledger's "not reached")
H17 `owns_string` stores at the terminator; H22 allocator mix; H29 a value clause over a nested instance (sorted
list) broken before an automatic fold; H31 own `forall` programs; H32 sequences; H34 `f__wf` facts (only
`wf_keep_facts` was read); H36, H38 (A2's and A3's). Also not tried: `--strict-init`, `--strict-owner`, MSan runs
(no verified program needed one), `CERASTES_KEEPS` walks, getters with `cerastes_old_value`, `tests/long`.
