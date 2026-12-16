PASS

# Soundness re-read B2 — Audit B's fixes, refs/tmp/m4.6-s2-bl1 (124fb9c6) to refs/tmp/m4.6-s2-b2 (18196045)

(Saved by the orchestrator from the auditor's hand-back.) No blocking item. Probes on frozen b2 (sha256 c82b5b73…), at
most 2 runs at a time; scratch `/tmp/claude-1000/s/015643771245/scratchpad/audb2/` (`p/`, `out/`, `run.sh`, `verq.sh`).
Lines are `src/backend/encode.cpp` in audit-b2 unless named.

## Should fix
1. **An assigned range-parameter copy reaches a string call with the entry parameter as its root** (the one write the
   tracking misses). `p/t6_g1.c`, `p/t6_g2.c` (`requires cerastes_reads_range(p, 4) && p[3] == 0`, `ensures r <= 3`):
   `{ char b[8] = "abcdefg"; p = b; return my_strlen(p); }` and `{ ...; p = b; const char *r = p; return my_strlen(r); }`
   are accepted by the encoder and fail at the call (exit 1, "permission: searches `p` for the terminator … without
   holding every element up to the end of its buffer"): G1 holds, the reason misleads, a true program of the shape
   fails the same way. Cause: `settle_string_params` (20359-20370) tests assignment only for string-atom parameters;
   the parameter arm of `string_shape` (20459-20511) refuses only `address_taken`; `r.local` is set only on the local
   arm (20522), so `str_parent` (32566-32570) never records a parameter copy. Record 0075 item 6: any other argument
   is refused at the call. Present in b1. Fix: record a use for a range-parameter root, directly and as a local's
   initializer, refuse on `vir::assigned_params` (steps allowed for the direct form); one pin per form; the twin
   `r = p; p++; my_strlen(r)` (`p/t6_g4.c`) verifies and should keep doing so.

## Notes
2. `element_ok` (20450-20455) relies on decision 0012 (every pointer conversion refused); unpinned; it passes any
   non-enum integer element equal by bits and signedness (`vir.h:183-187`: `char8_t`/`unsigned char`, `char`/`signed
   char` look alike). Nothing mismatched reaches it today. The pointer-local arm (20513-20523) has no element test
   against the callee (the declaration gate at 32560 covers it). Suggested pin: `f_uc((const unsigned char *)c8buf)`.
3. The double-read internal error remains for every other refused call in `owning(n)`'s count:
   `CERASTES_OWNING_N(two())` gives `call_in_annotation` + `internal_inconsistency`, exit 3 (`p/t8_owning_call.c`);
   `cerastes_strlen(s) + two()` three errors (`p/t8_owning_mix.c`). Cause `owning_count` (7381, read twice from 7508).
   Fail closed, predates the fix.
4. Unpinned: the `address_taken` arm of the ancestor refusal (20377; probes w03, w17, k2–k4 fire it); Part A's
   initializer test in an order-sensitive file (3810), e.g. `uint8_t b[4] = "ab"` after a `char8_t` mention.
5. `scripts/cerastes-fe.sh --il_display` from the audit worktree exits 2 with 33 "macro CERASTES_… cannot be defined
   here (decision 0008)"; from the main worktree 0 (an audit-worktree artifact).
6. `encode.cpp:14078` tests `t.name == "char"` on `VType::name` from `render_type` (front end's spelling), not the
   interned name. Outside the diff.

## Decision points
1. Character test order-independent, exactly the three types: four sites (3810, 20065, 20165, 32560) via
   `edg_character_type` (19865-19876). Both orders (`p/t1_order_*.cpp`, 17 functions): the same 10 refused (`char8_t`,
   its typedef, `owns_string` on it, `wchar_t`, `char16_t`, `char32_t`, `bool`, 8-bit enums, `short`), the same 7
   accepted (the three, `uint8_t`, `int8_t`, a `const` typedef of `unsigned char`, `owns_string` on `unsigned char`).
   C23 (`p/t9_c_types.c`): `_BitInt(8)`, `wchar_t`, `_Bool`, `int`, `char **`, `volatile char` refused; a pointer
   typedef, `int_least8_t`, `uint_fast8_t` accepted. Casts (`p/t2_*`, `p/t3_*`): nothing reaches a call (decision
   0012; EDG errors).
2. Pointer-local roots: no missed write through a local (63 forms in C23: nested blocks, `&q`, loops, comma,
   assignment as a value, compound assignment, initializers with side effects, a callee writing through `&q`, `goto`);
   C++ references, lambdas, structured bindings refused. Own steps accepted by design; wrong claims fail. G1
   (`lower.cpp:17332-17481`): the root supplies only the window end.
3. The erase drops no mark another path needs (`refuse` 20100-20106 after `reject_string`; reached only from `expr`'s
   call handler 23473-23475 after the mark at 17836; silent `reject` only under `cx_.suppress`). Probes `p/t8_*`.

## Reproduced
IL facts (`p/il_plus1.c/.cpp`, `p/il_types.cpp`); Audit B's probes on b2; the five rejected pins in the working tree
(`str_reject_char8_after_uchar.cpp`, `str_reject_char8_first.cpp`, `str_reject_arg_local_chain.c`,
`str_reject_arg_local_chain_stepped.c`, `str_reject_strlen_owning_count.c`) in every declared mode.
