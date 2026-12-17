// expect: verified
// expect: native-ok
// mode: c23, c++20
// timeout: 900
// Pins: 0075 item 6 (iii): an owns_range parameter: the function stores the zero first (the ground term of the zero cell), then calls strlen at offset 0 and 1; the range is given back and the stored zero is known after
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: verifies in both modes; question 160 (b3 run, time: 96 s a run at -j 5): the caller use_terminate moved to str_call_range_owns_caller.c, no expect line changed Moved to tests/long/ in M4.6 session 3 (record 0057: Silicon did not finish within 300 s on the macOS CI runner; 35 s (c23) and 45 s (c++20) on the x86-64 workstation)
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

size_t terminate(char *buf, size_t m)
    CERASTES_REQUIRES(cerastes_owns_range(buf, m) && 2 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(buf, m) && r <= m - 1 && buf[m - 1] == 0)
{
  buf[m - 1] = 0;
  size_t a = my_strlen(buf);
  size_t b = my_strlen(buf + 1);
  CERASTES_CHECK(a == 0 || b + 1 == a);
  (void)b;
  return a;
}
