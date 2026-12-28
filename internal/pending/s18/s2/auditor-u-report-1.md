# Audit U (Opus), S18 session 2, snapshot u1 = ab1a8ba755 against w0: the hand-back as received (22:4xZ), kept by the orchestrator

**Verdict: BLOCKING, on U-1 only (the `switch` body refusal, fixed since). No unsoundness found; everything below fails closed.** Probes: `S/auditor-u/probes/` (`man`, `gen`, `ctx`, outputs `out/<file>.<std>.<w0|u1>.txt`).

- **U-1, blocking:** `check.cpp` 9562 to 9634: the Switch arm never called `chain_condition_rules` (`man/sw1.c`, `sw3.c`). No second place of this kind (192 generated functions in nested blocks, 240 around kept walks; accepted or refused alike on both builds). Self-test cases owed: a step in a `switch` body, `when_head_only` before a `Switch`; a test program.
- **U-2, should fix or decide:** item 19's list of later uses is too short, and "each is `permission`" is wrong. Verify on w0 and fail on u1, after `v = have && chain->value > 0;`:
  | Later use | u1 | Probe |
  |---|---|---|
  | loop whose invariant holds `cerastes_reads(s->head->value)` or `(n->next->value)` | `permission` at loop entry | `h1.c`, `h2.c` |
  | lemma call whose contract reads `*s->head` | `permission` | `h4.c` |
  | ordinary call whose contract reads `*s->head` | `permission` | `h5.c` |
  | `n->next == n`, `n->next != m` | `pointer-comparison` | `f5.c`, `k2.c` |
  | same statement: `(a && n->next->value > 0) \|\| n->next == m` | `pointer-comparison` | `k2.c` |
  | `m != NULL`, `m` loaded from `k->next` before a written fold of `k` | `lifetime` | `k1.c` |
  | address `&chain->x` (listed) | `null-dereference` as well as `permission` | `h3.c`, `d1.c` |
- **U-3, time:** reads under different flags fork Silicon's paths: tree, 4 flags (`p3.c`) 94 to 265 s CPU; tree, 6 flags (`p1.c`) 128 s on w0, no verdict in 280 s on u1; list, 6 flags (`q1.c`) 22 to 30 s; tree, 2 flags (`q2.c`) 83 to 92; one flag three times (`q3.c`) no growth.
- **Suggestion for U-2 and U-3:** emit `C` only in a function that holds a written `CERASTES_FOLD` or `CERASTES_UNFOLD`. Six functions with an unset link and no written fold (write, call, walk, second node, hand-over) verify on w0 (`r1.c`, `r2.c`). Every regression of U-2 but `k1.c`, and all of U-3, is in a function without one. That no other statement needs `o` closed is inferred.
- **Notes:** U-4 dropped conditions over plain locals (`have + 1 == 2`, `b == 1` with `_Bool`, `fp != NULL`, `u > -1`); U-5 a leak can be reported twice at one line (`s1.c`); U-6 untested checker arms (a null statement in the range, the owning, frozen, `ref_to_uninit`, zero-filled, compound-literal flags; the `Decl` arm of `stmt_writes`); U-7 (older) `lint_viper.py` reports `h1.c`'s loop place on w0's text too.
- **Attacked and not broken:** 10 wrong functions refused in w0's categories (`s1.c`), 6 correct ones verify (`s2.c`); `chain_condition` against `unfold_condition` arm by arm; 56 generated functions verify on u1 (`g11` to `g14`), 150 more give only `lifetime` on an unowned parameter; `uncond.py` over 49 program pairs, 680 guards: 0 failures; the self-test; kept walks (`l2.c`).
- **Not reached:** no verdict on either build in 280 s: `p2.c`, `ctx/w5.c`; the corpus, `run_tests.py`, the drafts; Silicon in C++20 beyond `g11.cpp`.
