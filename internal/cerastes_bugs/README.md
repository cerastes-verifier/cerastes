# cerastes bugs

Bugs in cerastes itself that were shown from outside its own tests. One file per bug, numbered like the decision
records and like `internal/edg_bugs/`: `NNNN-short-name.md`, in a series of its own from `0001`. Set up on
2026-12-27 on the owner's word ("Track the cerastes issues much like how we track EDG issues so that they can be
referenced and actioned"), with the lane MF (`internal/notes/formalizations.md`), whose oracle is expected to be
the first source of entries.

- **What counts.** A defect of cerastes at a named commit, with a program that shows it, found by one of:
  - **the security evaluation** (S10; `.claude/plans/s10-security-evaluation.md`, §3): a finding of an area's
    evaluator that an independent round confirmed on the frozen build. The file says "Found: by S10's evaluation,
    area A<n>"; its "Suggested fix" and "Impact" are written by the fix part (§4 of that plan);
  - **the oracle** (lane MF, F1): a program cerastes verifies in which Cerberus, CompCert's interpreter or a
    sanitizer reports undefined behaviour; a difference between EDG's reading of a C++ program and g++'s and
    clang's;
  - **a component unit** of the lane: a rule cerastes applies that the unit's semantics refutes;
  - **an upstream report that reproduces** in a shape cerastes emits (Silicon, Z3);
  - **a reading** from outside a session's own work (a reference semantics, a paper, another tool's test).
- **What does not.**
  - A form that is refused and pinned with a home (`internal/notes/m8.md`, `m4.8.md`): it has its home already.
  - A finding of a session's own audit, which that session fixes or pins under the session protocol.
  - A bug in upstream EDG: `internal/edg_bugs/`.
  - A deliberate strictness (cerastes refuses what the standard defines, on a record's word): a row of the
    lane's ledger, citing the record item, not a bug.
- **Kind comes first** (the owner's rule for every question about a limit): each file says in its header whether
  the bug is **unsound** (a wrong program verifies), **fail closed** (a right program is refused or gets exit 3),
  or a **wrong message** (the right verdict at the wrong line or category).
- **An unsound one goes to the owner at once**, by the handoff's §4 (a push notification and the question in
  text), the moment its reproducer is confirmed, and it blocks as any wrong verification does (`plan.md`, "Running
  a session"). The file is written first, so the message can name it.
- **Who fixes.** A cerastes session, never the lane: the lane writes the file and stops. The fix names the bug's
  number in its commit and in the record item it amends, lands with a must-fail twin made from the reproducer
  (invariant 2), and the file's status then gives the commit.
- **An upstream cause** (Silicon, Z3) keeps its file here, because the question for cerastes is which emitted
  shapes reach it and what the encoder does about that. The text for the upstream report is drafted in the file;
  the owner files it (assumed by analogy with EDG, decision 0003 item 6).

## Format

The shape of `internal/edg_bugs/`, with what a verifier's bug needs:

```
# NNNN — <what is verified, refused or reported wrongly>

- **Kind:** unsound | fail closed | wrong message
- **Found:** <date>, by <the oracle | unit Un | upstream issue | a reading>, at cerastes `<commit>`
  (pins: EDG `<..>`, Silicon `<..>`, vlibc `<..>`)
- **Status:** open | with <row or question> | fixed in `<commit>` (record NNNN item N amended) | not a bug: <why>
- **Records:** the record items whose rule is involved
- **Upstream:** <the upstream issue, or "not filed">   (only for an upstream cause)

## Summary
## Reproducer
The whole program, with the `// expect:` lines cerastes's tests would carry.
**Actual:** what cerastes says.  **Expected:** what it should say, and by which clause of the standard.
## Confirmation
Who else says so: each oracle with its version, switches, command and output; or the unit's theorem.
## Analysis        (which rule, which step of the pipeline: front end, encoder, lowering, prelude, Silicon)
## Suggested fix   (or `## Fix` when it is fixed)
## Impact
Who meets it, since which commit, and which existing tests' verdicts a fix would change.
```

A reproducer is a program the finder wrote or one of cerastes's own tests; a program taken from another project
is named by its path and commit there and not copied in, unless its licence allows it and the notice is kept.

## Index

| No. | Bug | Kind | Status |
|---|---|---|---|
| [0001](0001-qualified-function-type.md) | A function declared through a qualified function type (`volatile fun g;`) is verified; gcc reads `volatile` as "does not return" | unsound | open, S10's fixes |
| [0002](0002-asm-label-after-definition.md) | An asm label on a later declaration of a defined function is dropped in C, and gcc applies it: a call of `strlen` reaches the program's own function | unsound | open, S10's fixes |
| [0003](0003-invalid-text-verified.md) | A text that is not a valid program is verified where the front end only warns (`int a[] = 1;`, `void main`) | wrong message | open, S10's fixes |
| [0004](0004-status-3-after-a-loop-over-two-owners.md) | A read behind a loop over owning members ends in status 3 beside the right `lifetime` error | fail closed | open, S10's fixes |
| [0005](0005-free-beside-a-callee-that-asks-live.md) | `a[f(&h)] = (free(p), 7)` is verified where `f` asks `cerastes_live(h->p)`: the open order of the call and the `free` is not seen | unsound | open, S10's fixes |
| [0006](0006-status-3-call-through-a-pointer-to-one-of-two-cells.md) | A call that owns `**h` ends in status 3 where the pointer may name one of two cells (`*pp == a || *pp == b`) | fail closed | open, S10's fixes |
| [0007](0007-macos-predefined-macros-are-not-the-compilers.md) | On macOS the front end predefines other macros than gcc and clang (`__STRICT_ANSI__`, the deployment target, `__BOOL_WIDTH__`): `#if` takes a branch that no build takes | unsound | open, S10's fixes |
| [0008](0008-macos-macro-gate-was-measured-on-linux.md) | The gate on configuration macros was measured on Linux; on macOS `#ifdef memcpy` and about 160 more names pass it | unsound | open, S10's fixes |
| [0009](0009-types-of-the-compilers-headers-on-macos.md) | `sizeof(va_list)` and, with gcc, `sizeof(max_align_t)` are not the build's on macOS | unsound | open, S10's fixes |
| [0010](0010-pointer-identity-in-a-proved-contract.md) | `p != q` in a `requires` is proved for a pointer one past one object and a pointer to the next, which are equal in the run | unsound by the letter; no wrong code known | open, question 2416 |
| [0011](0011-stale-guard-behind-or-and.md) | `(a \|\| drop(p)) + *q` is verified and is a use after free in every build: the row behind a branch is guarded by an overwritten temporary | unsound | open, S10's fixes |
| [0012](0012-place-of-a-call-read-after-the-call.md) | `(c ? push(&b->buf[b->n], &b->n) : 0) + b->buf[0]`: the call's place is read after the call changed it | unsound | open, S10's fixes |
| [0013](0013-dead-pointer-value-in-its-own-operand.md) | `p == (free(p), q)` and `((free(p), p) < e) + ..`: the pointer is checked alive before the `free` and used after it | unsound | open, S10's fixes |
| [0014](0014-member-of-a-conditional-null.md) | `&(c ? &s : NULL)->y` is verified although `c` may be 0 | unsound | open, S10's fixes |
| [0015](0015-read-above-an-increment.md) | `*(p + x++)` with `p == &x` is verified: a read above a write is taken for ordered | unsound | open, S10's fixes |
| [0016](0016-effect-inside-a-literal-is-not-seen.md) | An effect inside a compound literal is not seen by a structure copy and by an initializer list | unsound | open, S10's fixes |
| [0017](0017-noreturn-through-a-typedef-is-dropped.md) | `typedef void handler(int); noreturn handler fatal;`: the `noreturn` is dropped without a word, and the compilers act on it | unsound | open, S10's fixes |
| [0018](0018-noreturn-spreads-to-other-functions.md) | `noreturn` on one function spreads to others of its type without a body: the code behind their calls is not checked | unsound | open, S10's fixes |
