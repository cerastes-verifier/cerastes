// expect: rejected cerastes-unsupported_expression @ L23
// mode: c23, c++20
// twin: tests/memory/lit_strlen_arg.c
// Pins: a conditional of two literals as a string argument: refused (M8), a conditional's arm is not a value site
// Pre-registered from record 0075 item 10 (question 638: a conditional's arm) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (calibrated: R1, the base binary reports it so; the argument is a conditional, not a literal)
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

size_t pick(int x)
{
  return my_strlen(x != 0 ? "abc" : "de");  // <- here
}
