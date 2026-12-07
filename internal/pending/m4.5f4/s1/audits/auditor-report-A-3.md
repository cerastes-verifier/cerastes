# Auditor report A-3: re-read of the S1 fix (M4.5f4 session 1)

**Verdict: no blocking finding.** The fix does what it claims, m9.c is now refused, and I found no wrong program that verifies through the remaining limit. Two should-fix items: the new branch has no test in the tree, and the remaining limit is not in record 0071.

Binary under test: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/s1fix/bin/cerastes`. It is byte-identical to `build/cerastes` (`cmp`), and the worktree's `src/backend/encode.cpp` carries the hunk (lines 7661-7672).

## Checks

### (1) The new branch — HOLDS

- **Where:** `src/backend/encode.cpp:7661-7672`, first statement of `close_source`'s cover loop.
- **Condition:** `cv.marked`, and the leaf's pointer type points to a structure for which `holds_list` is true. `holds_list` (:7131) is the reader's recursive definition, so a marked member pointing to a holder of a list is caught too.
- **Where `marked` comes from:**
  - `OwnLeaf.marked` (`leaf_is_marked`, :7110) for a site over a structure, by-value nests included (:7631-7640).
  - The member's `ref_to_uninit` flag for the `owns(p->q)` cover (:7654).
- **Fail closed:** it rejects with `Diag::unsupported_annotation` at the atom's position and returns before `leaf_clause` (:7743) builds anything. It runs before the `lists` gating, so it does not depend on `env.contract`, `block` or guards.
- **Callers:** `apply_owning_closure` (:7957) for contracts, `apply_invariant_closure` (:8020, :8027) for loop invariants. Both arms reach the branch (probes c1, c2, c3, c5, c6, c9 below).
- **The marked-site early return** (:7600-7611) comes before the loop, but it refuses by itself through `holds_list` on the site's pointee, which counts marked leaves (probe c7).
- **Complete types:** shown by observation, not by a trace. m9.c is refused in both modes, and c1 to c9 use the same declaration order. I did not trace that every `struct_info` has returned before any contract is closed; the only source statement I read is the comment at :7226 ("declaration_level_checks runs first").

### (2) m9.c refused, named probes unchanged, positives verify — HOLDS for what I ran

Runs were sequential, one verifier at a time, in c23 and c++20 unless noted.

| Probe | Result |
|---|---|
| `a2/p/m9.c` | exit 2, `cerastes-unsupported_annotation` at line 7: "the block of `head` is a `ref_to_uninit` owning member that points to a structure that holds a list (M8, record 0071 item 4)" |
| `a2/p/m9c.c` | exit 2 at L4 (`struct_info`'s member-level message) |
| `a2/p/m6.c`, `m7.c` | exit 2 at L5 |
| `a2/p/m8.c` | exit 2 at L4 |
| `a2/p/m10.c` (unmarked twin) | verified, exit 0 |

- **Positives, c23 only:** `tests/memory/own_list_push.c`, `own_list_pair.c`, `own_list_create_release.c`, `own_list_fold_at_call.c` all verified, exit 0.
- **Not reproduced:**
  - `/tmp/claude-1000/auditA/p/m1.c` to `m4.c` and `build/m4.5f4/s1/fb/p/h1.c`.
  - The other 8 positives, and c++20 for any positive.
  - The fixer's `regen_vpr.py` / `vprdiff` (8854 identical), `rejections.py`, the VIR self-test and `format.sh --check`.

### (3) The remaining limit — HOLDS on every probe; not proved exhaustively

The limit: with m9's declaration order, a marked member that no block site covers is not refused. Probes are in `/tmp/claude-1000/s/641816129558/scratchpad/a3/`, all with m9's three declarations.

**Every covering form is refused (exit 2, c23):**

| Probe | Form | Refused by |
|---|---|---|
| `c1.c` | `cerastes_owns(*s)` | new branch, L8 and L9 |
| `c2.c` | `cerastes_owns(s->head)` | new branch, through the :7642 cover |
| `c3.c` | `ensures` `owns_block(r)` | new branch, L8 (also c++20) |
| `c5.c` | site over a structure with `struct stack` by value | new branch |
| `c6.c` | `owns_block(s)` in a loop invariant | new branch, L13 |
| `c9.c` | bodiless callee `take(struct stack *s)` with `owns_block(s)` | new branch, at the callee's contract, L8 (also c++20) |
| `c7.c` | `ref_to_uninit` parameter site | the marked-site refusal (:7606) |
| `c4.c` | `CERASTES_OWNING static struct stack *g` | record 0071 item 3 at the variable (:21746) |
| `c8.c` | `static struct stack gs` | item 3 at the global (:694) |

c4 and c8 matter because `deep_expr` and `global_closure` (:6678, :6695) call `close_struct` without going through `close_source`. They are closed off upstream by the item 3 refusals, which hold in m9's order.

**Body-only use (no site anywhere) — every wrong program is caught:**

| Probe | Program | Result |
|---|---|---|
| `w0.c` | correct: malloc stack and node, `s->head = n`, free both | verified (c23, c++20) |
| `w1.c` | node left in `s->head`, only `s` freed | `leak` at L16 (c23, c++20) |
| `w2.c` | second node below the head never freed | `leak` at L20 (c23, c++20) |
| `w3.c` | `free(s->head)` twice | `invalid-free` at L16 |
| `w4c.c` | a borrower grows the list under the head, caller frees only the head | `leak` at L28 ("still owns a list of `struct node`") |
| `w5.c` | `reads(*s)` then `s->head->value` | `permission` at L10 |
| `w6.c` | read `s->head->value` after `free(n)` | `permission` at L16 |

Two drafts (`w4.c`, `w4b.c`) were refused for unrelated reasons (bodiless list contract; argument not a variable); `w4c.c` replaced them.

**UNCLEAR remainder:** user predicates over `struct stack *` and C++-only forms (references, member functions) were not probed. `src/vir/check.cpp:1393` reads as refusing a read predicate over a structure with an `owning` or `ref_to_uninit` member; I did not run it.

## Findings

### Blocking
None.

### Should fix

**SF1. The new refusal has no test in the tree (invariant 2).**
- The message at `src/backend/encode.cpp:7669-7670` appears nowhere under `src/`, `tests/`, `scripts/`, `doc/` or `internal/` except `encode.cpp`.
- No file under `tests/memory/` has m9's order (`grep "struct stack \*owner"` is empty). The two existing pins, `own_list_reject_marked_leaf.c` (L15) and `own_list_reject_marked_holder.c` (L19), are the earlier refusals.
- Fix: file m9.c as `rejected cerastes-unsupported_annotation @ L7`, modes c23 and c++20. Report A-2 said L4; with this second-line fix the line is the atom's, L7.
- Worth adding: `c2.c` (the `owns(p->q)` cover) and `c6.c` (the invariant arm), which enter the loop by other routes.

**SF2. Acceptance still depends on declaration order, and record 0071 does not say so.**
- `w0.c` verifies; the same body with `next` declared before `owner` (m9c's order) is refused at the member by `struct_info` (:35282).
- This is fail closed in every probe above, but a correct program is accepted or refused by member order.
- A grep of `internal/decisions/0071-recursive-owning-fields.md` for the limit (declaration order, "never covered", `close_source`) found nothing; I did not read the record through.
- Option (a): write the limit into item 4 / "Not built" M8 and pin `w0.c` as the accepted side.
- Option (b): make `struct_info` decide from the EDG type (the walk report A-2 proposed), so the member is refused in every order and `close_source` stays as the second line. The fixer's report offers this.

### Nits

- N1. A function with the site in both `requires` and `ensures` gets the message twice (`c1.c`, `c2.c`, `c5.c`: L8/L9 or L9/L10). Harmless.
- N2. In m9's order the error points at the contract atom (L7), not the member's marker (L4), and names `head` without its structure. It is a C source line, so invariant 7 holds; the user sees two messages for one rule depending on order (same root as SF2).

## Housekeeping

- Nothing edited or committed; advisor not called; `cerastes-vir-selftest` not run.
- Writes only under `/tmp/claude-1000/s/641816129558/scratchpad/a3/`.
- No process of mine is running. The `viper_mutate.py` lane (PID 761445) was left alone.
