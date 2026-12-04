// expect: error invariant-entry @ L28
// expect: error invariant-preserved @ L40
// expect: error invariant-preserved @ L53
// expect: error invariant-preserved @ L67
// expect: error precondition @ L80
// mode: c23, c++20
// twin: tests/memory/ptr_spec_loop_offset_apply.c
// Pins: 0065 item 10 (audit round C-c, T2): a reading application at an offset in a loop invariant, each wrong for one reason: the value is wrong on entry (`first(a + 1, 3) == 1`: invariant-entry), the body overwrites the first cell of the interval (`a[1] = 7`) or its last (`a[3] = 7`, with `lastof`) so the value is not preserved, the same for a parameter (`p[1] = 4`), and a callee whose `requires` fails at the invariant (`first(a + 1, 0)`: the precondition `1 <= n` of `first`). (The fifth function was a callee with a quantified clause at `a + 1`; since question 543 that application is rejected: negative/ptr_spec_reject_apply_quantified_callee.c)
// Pre-registered from the auditor's probes of round C-c, before any run in this file: the rows of probes b3s_n_entry, b3s_n_w1, b3s_n_w3, b3s_p_write (one error each, both modes), and, after question 543, the fifth function repaired by hand: a precondition of `first` at the invariant (`first(a + 1, 0)`; first run: matched, `precondition` at the invariant's line, both modes)
#include <cerastes.h>

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[0];
}

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int entry_value(void)
{
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && first(a + 1, 3) == 1)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}

int write_first_cell(void)
{
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && first(a + 1, 3) == 2)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[1] = 7;
    i++;
  }
  return a[0];
}

int write_last_cell(void)
{
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && lastof(a + 1, 3) == 4)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[3] = 7;
    i++;
  }
  return a[0];
}

int param_write_first_cell(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && p[1] == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && first(p + 1, n - 1) == 3)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[1] = 4;
    i++;
  }
  return 0;
}

int precondition_fails(void)
{
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && first(a + 1, 0) == 2)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}
