// expect: error invariant-entry @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_spec_loop_offset_apply.c
// Pins: record 0067 item 10: closes the S55 survivor groups "bound-widened of the guard" and "clause-dropped" of an invariant row of the argument `a + 6` of a reading application (ptr_spec_loop_offset_apply_wrong.c's rows 206 and 210): the loop starts with i == -1, so the guard `0 <= i && i <= 3` of the application's rows is false at entry and only the clause `0 <= i` fails (invariant-entry); the argument `a + 6` is past the end of `int a[4]`, so a row whose guard were widened to include -1 would add an `out-of-bounds` error
// Pre-registered from record 0067 item 10, before any run: one `invariant-entry` at the invariant in both modes
#include <cerastes.h>

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[0];
}

int argument_beyond(void)
{
  int a[4] = {1, 2, 3, 4};
  int i = -1;
  CERASTES_INVARIANT(0 <= i && i <= 3 && first(a + 6, 1) == 2)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}
