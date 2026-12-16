// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/str_call_range_owns_caller.c
// Pins: 0075 item 6 (iii): the callee's contract gives r <= 3; r <= 2 is claimed
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: check at the marked line (the twin of the split-out str_call_range_owns_caller.c)
#include <cerastes.h>
#include <stddef.h>

size_t terminate(char *buf, size_t m)
    CERASTES_REQUIRES(cerastes_owns_range(buf, m) && 2 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(buf, m) && r <= m - 1 && buf[m - 1] == 0);

size_t use_terminate(void)
{
  char buf[4] = {'a', 'b', 'c', 'd'};
  size_t r = terminate(buf, 4);
  CERASTES_CHECK(r <= 2);  // <- here
  return r;
}
