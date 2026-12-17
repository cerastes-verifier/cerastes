// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (iii): the caller of an owns_range parameter's function: the range is handed over and given back (the callee is declared; its body is tests/long/memory/str_call_range_owns.c)
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: verifies in both modes. Split out of str_call_range_owns.c (b3 run, time)
#include <cerastes.h>
#include <stddef.h>

size_t terminate(char *buf, size_t m)
    CERASTES_REQUIRES(cerastes_owns_range(buf, m) && 2 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(buf, m) && r <= m - 1 && buf[m - 1] == 0);

size_t use_terminate(void)
    CERASTES_ENSURES(r, r <= 3)
{
  char buf[4] = {'a', 'b', 'c', 'd'};
  return terminate(buf, 4);
}
