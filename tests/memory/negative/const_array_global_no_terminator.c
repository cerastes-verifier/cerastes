// expect: error out-of-bounds @ L25
// mode: c23, c++20
// twin: tests/memory/const_array_global_string.c
// Pins: a const char array listed without a zero ({'a', 'b', 'c'}) passed as a string: no terminator cell is held, so the string parameter's precondition fails at the call (out-of-bounds), as for the mutable global of str_call_global_no_terminator.c (calibrated: the same category and line rule)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: out-of-bounds at the marked line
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

static const char K[3] = {'a', 'b', 'c'};

int main(void)
{
  size_t n = my_strlen(K);  // <- here
  (void)n;
  return 0;
}
