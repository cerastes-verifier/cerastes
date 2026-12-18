// expect: error overflow @ L17
// mode: c23, c++20
// twin: tests/memory/verifast/strlen.c
// Pins: strlen.c, a weakened precondition (the bound `-disable_overflow_check` hides): without `cerastes_strlen(s) <= INT_MAX` the `int` index `i++` may overflow (a string of more than `INT_MAX` characters); the one error is `overflow` at the increment, which stands in the `for` line
// Pre-registered from the port's own claims (record 0075 Part P), before any run: overflow at the marked line (the invariant, the measure and the postcondition need nothing of the bound that the casts do not guard)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int vf_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && 0 <= r && (size_t)r == cerastes_strlen(s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (size_t)i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - (size_t)i)
  for (;; i++) {  // <- here
    if (s[i] == 0) {
      break;
    }
  }
  return i;
}

int main(void)
{
  int n = vf_strlen("Hello, world!");
  CERASTES_CHECK(n == 13);
  (void)n;
  return 0;
}
