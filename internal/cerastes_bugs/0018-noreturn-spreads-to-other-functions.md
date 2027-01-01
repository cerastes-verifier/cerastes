# 0018 — `noreturn` on one function makes others of its type "not returning", and the code behind their calls is not checked

- **Kind:** unsound
- **Found:** 2027-01-01, by S10's evaluation, the confirmation round of the reserve area R1 (CR1-01), at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0015 item 4; 0046 item 5; 0011 item (8) has the C++ form of the GNU attribute only
- **Upstream:** route (a) has a defect of EDG in it (`decls.c` 6120 to 6152 writes the composite type over the typedef's own type; upstream's lines, the stock `cpfe` shows it); not reproduced on unmodified upstream main, not filed yet

## Summary
The front end keeps "does not return" in a function's *type*, and types are shared. cerastes reads the flag as what the user said of *this* function. So a function without a body that merely shares the type gets `ensures false`, and everything behind a call of it is verified without being looked at.

## Reproducer
(a) Through a shared typedef, `internal/pending/s10/eval/R1/confirm-programs/m8.c`:
```c
typedef int query(void);
query getpid;
query stop;
__attribute__((noreturn)) int stop(void);
int main(void)
{
    int a[1] = {0};
    int i = 5;
    getpid();
    return a[i];
}
```
(b) Through `typeof` (or `decltype`) of such a function, `confirm-programs/m1.c`, with `tick` in another file:
```c
[[noreturn]] void die(void);
__typeof__(die) tick;
int main(void)
{
    int a[1] = {0};
    int i = 5;
    tick();
    return a[i];
}
```
and `n04_typeof_abort.c`, `__typeof__(abort) tick;`, where the program writes no `noreturn` at all.
**Actual:** `verified`, status 0 ((a) and `m1.c` in both modes, `n04` in C23).  **Expected:** `out-of-bounds` at the `return`. `m9.c` verifies `CERASTES_CHECK(r == 12345)` behind such a call: the kept Viper has `ensures false` on `get`.

## Confirmation
- **W1.** UBSan, "index 5 out of bounds": `m8.c` as C with gcc 16.2 and Apple clang 21 at `-O0` and `-O2` (as C++ it does not link); `m1.c` built with a second file that defines `tick`, the same. Found and reduced by an auditor (Opus), run again by the orchestrator.
  `internal/pending/s10/eval/R1/confirm.md`.
- `m6.c` gives the other function a contract of its own and still verifies; without the `_Noreturn` line (`m6t.c`) the same program is `out-of-bounds`.

## Analysis
`src/backend/encode.cpp` 12300 (`f->noreturn = x->does_not_return ..`) and 48614 (`user_declared_noreturn`). A function with a body in the file is safe and wrongly refused: a right one gets a `noreturn` error (`a10.c`, `m10.c`; fail closed).

## Suggested fix
To be written by the fix part (S10's plan, §4). The auditor's idea, read and not tried: `noreturn_writings` (`src/backend/encode.cpp` 15546) already reads where `noreturn` is written; "the flag is set if and only if a
declaration of this very function writes it, else refuse" would catch 0017 and 0018 both.

## Impact
To be written by the fix part (S10's plan, §4).
