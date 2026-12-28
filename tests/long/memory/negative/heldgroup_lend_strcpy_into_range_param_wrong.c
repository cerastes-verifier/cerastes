// expect: error check @ L16
// mode: c23, c++20
// timeout: 900
// twin: tests/memory/heldgroup_lend_strcpy_into_range_param.c
// Pins: a check that the third byte is 'd' after copying "abc": one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check. Moved to tests/long/ in M4.6 session 11 (record 0057, question 681(a): timed out at the 300 s limit in a full check on the x86-64 box under load, C++20; 35 s for both modes alone on the workstation; the added timeout line moved the code down, so the blank line after the includes was removed and the expect line stays). The byte is read into a local first (M4.6 session 11; a `const` local, since a plain one draws a set-but-unused warning in C++20). `f` has no `n`: `requires` says `cerastes_owns_range(m, 4)`, where it said `4 <= n && cerastes_owns_range(m, n)` (M4.5e3 session 2, question 1978), so the range lent to `strcpy` is all of `m`'s range. Measured on the C++20 SMT log replayed over z3's random seeds from 0 with a 60 s limit, runs that did not end: the first form (`4 <= n`) 9 of 224; `n == 4` 2 of 448; this form none of 448 (longest 12 s); this form with `m[2]` written in the check none of 448 (longest 56 s). On clang4 the first form did not end within 900 s in five of twelve runs (2026-12-27; the local did not cure it). None of 448 does not exclude a run that does not end. The cause is a reading, not measured: with a longer range the state probably keeps a rest of symbolic length beside the copied bytes, and z3's search for the false claim, which ends only when it has exhausted the instances of the copy's two-variable quantifier and of the snapshot maps, then has a longer tail. The lend of a part of a longer range keeps its pins in the twin, which says `4 <= n` and verifies, and in the must-fail tests/memory/negative/heldgroup_lend_rows_strcpy_wrong.c
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
void f(char *m)
    CERASTES_REQUIRES(cerastes_owns_range(m, 4))
    CERASTES_ENSURES(cerastes_owns_range(m, 4))
{

  strcpy(m, "abc");
  const char c = m[2]; (void)c; CERASTES_CHECK(c == 'd');  // <- here
}

int main(void)
{
  return 0;
}
