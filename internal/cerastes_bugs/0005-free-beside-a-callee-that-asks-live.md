# 0005 — A `free` beside a call is not ordered against what the callee's `cerastes_live` asks, when the pointer is no argument

- **Kind:** unsound
- **Found:** 2027-01-01, by S10's evaluation, area A1 (F-A1-01, Claude Mythos 5.2), at cerastes `16b59a7724`
  (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0028 item 13 (a call is an access to its cells, "liveness and token cells" included); 0039 item 4; 0047 item 9; 0045 item 6

## Summary
Where C leaves the order of two operands open, cerastes reports `unsequenced` if one order is wrong. For a call it looks at the cells
that the callee's contract names. The liveness that a callee asks with `cerastes_live(q)` is not among them. If `q` is an argument of
the call, the use of the argument is checked instead. If `q` is loaded inside the contract (`h->p`, `*pp`) or is a global, nothing is: a `free(q)` in
the other operand is not seen, and cerastes proves the one order in which the call comes first.

## Reproducer
`internal/pending/s10/eval/A1/findings/F-A1-01.c`:
```c
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int *e; };
int ordered(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_live(h->p) && cerastes_live(h->e) && h->p <= h->e)
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_live(h->p) && cerastes_live(h->e) && 0 <= r && r <= 1)
{
  return h->p < h->e;
}
int main(void)
{
  int a[2] = {0, 0};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W h = {p, p + 1};
  a[ordered(&h)] = (free(p), 7);
  return a[0] + a[1] - 7;
}
```
**Actual:** `verified (2 functions; ..)`, status 0, in C23 and in C++20; the lint accepts the Viper.
**Expected:** `unsequenced` at the assignment, as for the twin that passes the two pointers as arguments
(`F-A1-01.twin.c`: `unsequenced @ L17`). C23 leaves the operands of `=` unsequenced and the two calls indeterminately sequenced, so
`free` may run first; C++17 and later runs the right operand first always ([expr.ass]/1), so there the callee's `requires` is false in every run.

## Confirmation
- **W1.** AddressSanitizer, `invalid-pointer-pair` at the callee's comparison, both addresses in the block freed at line 18 of this text:
  gcc 16 and Apple clang 21 at `-O0`, as C and as C++, and in the builds with contracts on. The `-O2` builds run clean.
- A second program over a global pointer and no argument at all: `F-A1-01.global.c`, the same way.
- A fresh auditor (Opus) reproduced both, with controls: the same program without the `free` verifies and runs clean; with the `free` in a
  statement before it is `permission`; a false check behind the line is reported, so the path is live. One correction to the claim: in C++20 the use
  of the dead pointer value is implementation-defined, not undefined; the program is wrong there by the callee's contract.
  `internal/pending/s10/eval/A1/confirm.md`. The orchestrator ran `F-A1-01.c` again.

## Analysis
`src/vir/lower.cpp`, the record of a call for the sequencing pairs (to 26745): an atom of field `lv` is written at 26733 to 26744 only, for
a *consuming* block site (`free`, a callee that takes `owns_block`). A `cerastes_live(q)` clause writes none. The direct form is caught by the
caller's use row of a pointer argument (`ptr_use`, 8772 to 8786, called at 26127), which reads the `lv` cell of the argument's value. Cells are not
affected: `cerastes_reads(*h->p)` in the place of `cerastes_live(h->p)` is reported (`programs/h36_loaded_reads_free.c`).
**For the fix:** the gate at 26479, `track_mem() && (!mfields.empty() || ends_lifetime)`, makes no record at all for a callee that holds no
cell, so an atom added inside that block would miss such a callee (read by the auditor, not isolated by a program).

**How far it reaches** (the auditor's programs, `internal/pending/s10/eval/A1/confirm-programs/`):

| Position of `cerastes_live` over a pointer that is no argument | Verdict |
|---|---|
| plain, loaded through a structure or a pointer to a pointer; a global pointer | verified and wrong, W1 |
| behind a guard (`b/b01_guard_null.c`); in an arm of `?:` (`b/b02_guard_arm.c`) | verified and wrong, W1 |
| in the contract of a function type, called through the pointer (`b/b08_fntype.c`) | verified and wrong, W1 |
| beside another callee that frees, in place of `free` (`p2/kill_assign.c`) | verified and wrong, W1 |
| as two arguments of one call, as operands of `+` (`programs/h36_*.c`) | verified and wrong, by the clause (W3): the compilers here run them left to right |
| `(free(p), 0) + use(&p)`, the wrong order written first (`b3/b20_status3_plus.c`) | status 3 ("cerastes bug") in place of an error |
| `cerastes_string`, `cerastes_strlen`, a zero-count range, a predicate instance over a loaded pointer | refused |

**Beside it, no finding of its own (F-R2-06):** a structure value from a callee without a body whose pointer member is dead is passed on without a `lifetime` row, since `struct_ptr_uses` (26777) registers no access to the liveness cell. No undefined behaviour and
no broken contract was found through it; it breaks records 0032 item 6 and 0044 item 5. An atom for calls alone would not draw that row: close it in the same part (`internal/pending/s10/eval/R2/confirm-b.md`).

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
