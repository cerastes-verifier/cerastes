// expect: error out-of-bounds @ L25
// mode: c23, c++20
// twin: tests/memory/str_call_array.c
// Pins: 0075 item 6 (iii) (S61 (a) caller_noterm): a three-element array holding no zero is passed as a string: the row "some element of buf[0 .. 3) is 0" of str_fz fails at the call (out-of-bounds)
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: out-of-bounds at the marked line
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

size_t no_term(void)
{
  char buf[3] = {'a', 'b', 'c'};
  size_t n = my_strlen(buf);  // <- here
  return n;
}
