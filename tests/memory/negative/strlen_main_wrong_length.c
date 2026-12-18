// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/verifast/strlen.c
// Pins: strlen.c, a wrong length: `main` claims `vf_strlen("Hello, world!")` is 12; the literal's length is the constant 13 (record 0075 item 6 (i)), so the one error is the `check` (the call, the loop and the contract are fine)
// Pre-registered from the port's own claims (record 0075 Part P), before any run: check at the marked line
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int vf_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= INT_MAX)
    CERASTES_ENSURES(r, cerastes_string(s) && 0 <= r && (size_t)r == cerastes_strlen(s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (size_t)i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - (size_t)i)
  for (;; i++) {
    if (s[i] == 0) {
      break;
    }
  }
  return i;
}

int main(void)
{
  int n = vf_strlen("Hello, world!");
  CERASTES_CHECK(n == 12);  // <- here
  (void)n;
  return 0;
}
