# edg-backend-c report 2 (M4.7 s4): Audit C, F1

**Outcome: F1 fixed in `$W/src/backend/encode.cpp`, built, and carried to side722 (built).** [R]

## The change (`complete_fn_types`; `s4/edg-backend-c/f1.diff`)
- `reached_fn_types` / `signature_fn_types`: the function types a signature leads to, through pointees, elements and members; from a **parameter** also through the signature of each function type met (transitive); from the **result** one level, as before.
- A call written through a pointer to K1 gets the marked edges to the implementers of every type K1's signature reaches. A declared-only function's callers use the same walk.
- New message text where only the signature gives the edge: "`f` calls through a pointer to `k1_fn`, a function whose parameters or result lead to a pointer to `int (int)`, and `f`, converted to that type here, reaches `f` again ...".

## Checks
- `audit-c/p/d17`: `function_pointer_recursion` @ L6 (before: encoded). `d16b`, `d14`: refused as before. Control (`get_runner()` called, `run` not called): encoded, as before.
- Every test file that mentions a function type (606 files of `tests/`, each mode, before and after): diagnostics and kept Viper identical, 1137 runs, 0 differences (773 kept `.vpr`, 364 rejections; `edg-backend-c/two.sh`, `two.log`).
- Not run: `rejections.py` over the whole tree, the full `regen_vpr.py`, Silicon (the fix only adds refusals).

## Two points beyond the briefing's words (both only add refusals; say if you want either out)
1. **Transitive through a second function type.** With one level only, this still encodes a recursion: a foreign K1 calls our K2 implementer with its own structure, which stores `f` (K3), and then calls it. Probe `f1/transitive.c`.
2. **The same for a declared-only function** (`run_it(struct ops2 *)` in place of the K1 call): it was encoded before my fix and is refused now (`f1/transitive_declared.c`). Item 8's third bullet says "through a pointee or a member"; if you keep this, "and through the signature of a function type met in a parameter" belongs in the record.

A result's function type is deliberately not followed: following it refused the audit's control, and a function calls nothing through a value it only returns.

New tests for the test-mutator: d17 (must fail), its control (must verify), and the two transitive probes (must fail), all in `edg-backend-c/f1/` with `audit-c/p/pre.h` to be inlined. The record's limit sentence and doc page are unchanged by me.
