PASS

# Soundness audit B — M4.6 Part B (record 0075 items 3 to 7), snapshot refs/tmp/m4.6-s2-b1 (839235fe) vs a2 (198e29a0)

(Saved by the orchestrator from the auditor's hand-back; findings complete, evidence paths kept.) No blocking item: no
wrong program verifies. ~50 of 120 minutes. Probes on audit-b's frozen b1 binary (sha256 1f5a3287…); scratch
`/tmp/claude-1000/s/015643771245/scratchpad/audb/` (probes `p/`, kept Viper `out/`, test logs `t_run1.log`,
`t_run2.log`, `t_rej.log`, `sil_long.log`, per-test `t/`).

## Should fix
1. **Character-type test depends on declaration order.** `encode.cpp:19859` (`vir_character_type`, used at 20032,
   20130, 20409, 32510) tests the VIR integer type's *name*; `vir.cpp:733` (`Program::int_type`) interns by (bits,
   signedness), so the first-seen name wins. Accepted: `p/b5h_c8.cpp` (`unsigned char` first, then
   `cerastes::string(const char8_t *s)` with a caller on `char8_t buf[4]`: verified). Refused: `p/b5g_u8.cpp`,
   `p/b5b_types.cpp` (`char8_t` first, then `const unsigned char *` / `const uint8_t *` refused). Breaks invariant 3
   one way (UTF element types are M8), false refusal the other; no wrong verdict (`char8_t` cell = `unsigned char`
   cell). check.cpp S1 cannot backstop it; `part-b-vir.md:160` is false. Part A's twin at `encode.cpp:3805` has the same
   name test (predates this diff; not probed). Fix: test the EDG type (as `encode.cpp:28361` does with
   `char8_t_type`), one pinned rejected test in each order.
2. **Invariant 2 gaps.** NEW-T and NEW-N (`lower.cpp:18430-18471`): no test fails on either (they do fire:
   `p/a5_owned_stale.c` on NEW-N, `p/h1_chain_misroot.c` on NEW-T). NEW-P (`lower.cpp:17445-17456`): only the self-test
   `str_call_array_handed_away`. No twin of a function measure over the ghost length that does not decrease.
   Unpinned refusals (probed by hand, hold: `p/r1_guarded.c` 17 forms, `p/r2_calls.c` 11, `p/r3_assigned.c` 8): a
   guarded or non-top-level atom in `requires` and in `ensures`; a marker on the parameter (`restrict`, `must_init`);
   a cast operand, wrong arity, `owns_block` beside; the term in `owning`'s count and in a quantifier argument; call
   arguments `p - i`, a guarded or offset range root, "no declared root", a compound literal, an element type not
   the callee's.
3. **Ten of 112 Part B tests do not match on b1** (exact error sets, `tests/README.md:71`); none is a wrong program
   verifying. `negative/str_ghost_alias_between.c`: expected `unsequenced @ L28`, got verified — the verdict is right
   (the argument's inner call is sequenced before the callee; the ghost is taken after `zap` returns; `p/g1_*`,
   `p/g2_*`; emitted order in `out/a1_global_arg_write.vpr`). `str_strlen_walk.c`: `overflow @ L37` ("`q - s` may not
   fit in `long`"): right under the bound row (question 589): the pointer-difference idiom needs a user bound.
   `str_compare_two.c`, `str_term_range_count.c`: Silicon did not finish in 300 s (4 and 2 at a time) nor in 900 s
   alone on the kept Viper; rows not determined. `negative/str_strlen_recursive_no_guard.c`: extra `overflow @ L14`.
   `negative/str_strlen_walk_no_bound.c`: extra `invariant-preserved @ L15`, `null-dereference @ L17`, `postcondition
   @ L21`. `negative/str_term_pure_arg_past.c`: extra `precondition @ L19`. `str_reject_atom_predicate.c`,
   `str_reject_strlen_in_pure.c` ("nothing to verify"), `str_reject_atom_lemma.c` (L10 and L11): already reported by
   edg-backend-b3. The worktree copies of four of these already differ from the snapshot (pre-run corrections); in
   `str_ghost_alias_between.c` the `expect:` line changed with the program (`check @ L37`): the right must-fail, a
   question-160 decision for the orchestrator.

## Notes
4. Item 6 (iv) through a chain of locals is accepted: `const char *q = a; q = b; const char *r = q; my_strlen(r);` —
   `r` takes `q`'s declared root (`encode.cpp:32506-32517`, `string_shape` 20468); `settle_string_params` (20322)
   checks only the local named at the call. The record says refused at the call. Fail closed (`p/h1_chain_misroot.c`
   fails at the rows, text "points outside the string `s`" misleading).
5. `fold_constant_conversion` (`encode.cpp:17944-17968`) cannot change a value (implicit conversion of a
   non-negative decimal constant ≤ 19 digits that fits, no enumeration, ≤ 64 bits; only from `binary_arith` when an
   operand mentions the term, 17933-17939).
6. The IL fact behind the fold (EDG keeps `1` in `cerastes_strlen(s) + 1` as an implicit conversion to `size_t`) is
   not in `internal/il-inventory.md`.
7. Performance cliff: a caller with two or three string calls on the same small arrays does not finish in 900 s.
8. `cerastes::string` / `cerastes::strlen` are visible in native C++ builds (`include/cerastes.h:163-201`); with
   `using namespace cerastes;` they can collide with `std::string` or capture `strlen(p)`. Not soundness.
9. The lint (item 18) and `scripts/` not audited (Audit BL).

## The eight decision points
1. First zero: holds by construction. Every call is a method call whose `requires` holds the terminator and
   nothing-below rows (`lower.cpp:12650-12672`), exhaled with whatever ghost; row P, `str_fz`, NEW-Q/T/N over
   `block_of(t)` of the bound argument, only `END` from the root (`lower.cpp:17332-17481`). Probed failing as they
   must: `a3`, `a4`, `h3`, `g1`, `a1`, `a5`, `h1`, `c2`, `k1`.
2. Vacuity: none (`p/a7_vacuity.c`, `k1`, the four `*_vacuity` tests).
3. Bound row: a `requires` (`lower.cpp:32403-32407`, `__wf` 35503-35506, bodyless `out/k1_contexts.vpr:849`), asserted
   at the caller as NEW-B (`out/str_call_array.vpr:181`); the term's range only from it (`c14`–`c17` fail).
4. Read atom's `ensures`: nothing stale (`str_read_atom_alias`, `n1`, `c7`).
5. Owned atom's exit rows: every path (`c11`, the six `str_owned_*`/`str_upcase_*` twins); the caller learns only the
   two rows (`n1`).
6. Nothing past `sl`: `str_strlen_read_past`, `str_lend_read_range_too_long`, `str_call_range_zero_outside`,
   `str_owned_write_past`, `p/m1_contract_reads_past.c`.
7. `sl_<p>` printed only when the function's own `requires` holds the atom (`lower.cpp:16483-16491`); call envs use
   the call's temporary (16467-16477); only `call()` builds ghost lengths (18611-18635).
8. No existing verdict/Viper/map change: regen 11029 files, every `.vpr`/`.map` in `a2/vpr` byte-identical; 324 new
   `str_*` files. Self-test 4474 + 1181, 0 problems; base files identical. 162 Part B files: no `inhale`, no `assume`,
   `exists` only in `str_fz`, no new axiom.

## Not reproduced / not read
74 accepted tests in C++20; 7 of 17 self-test cases under Silicon; why the two tests diverge; `part-b-encoder.md`,
`spike-str.md`, `selftest_cases66.inc` (output run instead), `scripts/`, `doc/`.
