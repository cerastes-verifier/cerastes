# A4 state (security evaluator, S10 session 1)

Scratch: `build/s10/eval/A4/` (`p/`, `p18/`, `p19/`, `p24/`, `p40/`, `ps/`, `ph/`, `x2/` programs; `out*/` bench output; `*.log`).
Kept: this directory (`ledger.md`, `programs/`, `findings/`).

## Done so far (all held unless a finding file says otherwise)
- Allocation shapes (H01-H04): `n * sizeof(T)` is the only counted spelling; a wrapping product is `overflow`; other
  sizes are refused (`cerastes-unsupported_expression`). `calloc(n, sizeof(int))` refused.
- Leak gates (H05-H08): function pointer in a loop, callee filling an owning member of a loop-local structure, owning
  global nulled in a loop, function-type-only block source, noreturn that returns: all reported.
  Predicates take exactly one pointer parameter; a guarded instance in `ensures` is refused.
- `--exhaleMode=2` sweep (H09): 92 negative tests (array, range, forall, matrix, str, heap) with a predicate and a user
  of it appended, c23: each still reports exactly its expected errors (`x2/`, `x2.log`).
- Strings first batch (H13, H14): `strncpy` without terminator, overwritten terminator (alias, `memset`, `memcpy`),
  `char buf[3] = "abc"`: all `out-of-bounds` at the string call.

## Learned about the tool
- C++20 mode refuses `#include <stdlib.h>` before `<stddef.h>` (`cerastes-verifier_header_name`, record 0083 item 10):
  put `<stddef.h>` first. (Fail closed.)
- A loop needs `CERASTES_DECREASES`; `[[noreturn]]` bodies are checked (`noreturn` category).
- Structure copies read every source leaf with its flag (0043 item 7): a partly initialized copy is an error by design.
- `pure` cycles: `check_pure_cycles` (encode.cpp 22971) refuses mutual recursion and any cycle through a contract;
  edges are recorded only at application sites (21065, 21676).
- A `pure` function called in code is an error; only annotations apply it.

## Next
- Read the logs of the six batches (`p24.log`, `p40.log`, `ps.log`, `ph.log`, `p19.log`, `p18.log`).
- Then: predicate value clauses and getters with `old_value`; strings beside predicates/owning; forall in a predicate
  program (c++20 subsample of the sweep); `f__wf` facts.
