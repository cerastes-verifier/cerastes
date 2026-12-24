// expect: error noreturn @ L17
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_void.c
// Pins: the `void` function is `[[noreturn]]` and its `return;` inside the loop is reachable: the `noreturn` row, which lands after the loop, reports at that `return`
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, noreturn, at the marked line
#include <cerastes.h>
#include <stdlib.h>

[[noreturn]] void stop(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return;  // <- here
    }
    i++;
  }
  abort();
}
