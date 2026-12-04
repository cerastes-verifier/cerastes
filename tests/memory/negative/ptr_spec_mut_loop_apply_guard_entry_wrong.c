// expect: error invariant-entry @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_spec_loop_offset_apply.c
// Pins: record 0067 item 10: closes the S55 survivor groups "guard-true" and "bound-widened of the guard" of an invariant row of a reading application at an offset (ptr_spec_loop_offset_apply_frame_wrong.c's rows 121 and 203): the loop starts with i == -1, so the guard `0 <= i && i <= 3` of the application's rows is false at entry and only the clause `0 <= i` fails (invariant-entry); the application `lastof(a + 1, 4)` reads past the array, so a row whose guard were `true` (or widened to include -1) would add a `precondition` or `out-of-bounds` error
// Pre-registered from record 0067 item 10, before any run: one `invariant-entry` at the invariant in both modes. UNSURE: the clause may also draw its own errors for the application at entry (the frame form's `lastof(a + 1, 4)` is the callee of ptr_spec_loop_offset_apply_frame_wrong.c's first function)
#include <cerastes.h>

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int guard_false_at_entry(void)
{
  int a[4] = {1, 2, 3, 4};
  int i = -1;
  CERASTES_INVARIANT(0 <= i && i <= 3 && lastof(a + 1, 4) == 4)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}
