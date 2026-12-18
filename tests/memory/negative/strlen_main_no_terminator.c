// expect: error out-of-bounds @ L28
// mode: c23, c++20
// twin: tests/memory/verifast/strlen.c
// Pins: strlen.c, a missing terminator in the caller: the array holds three characters and no zero, so it is not shown to hold a string (record 0075 item 6 (iii): the row "some element of `a[0 .. 3)` is 0" is `str_fz`'s precondition at the call); the one error is at the call
// Pre-registered from the port's own claims (record 0075 Part P), before any run: out-of-bounds at the marked line (item 6 (iii): application.precondition of str_fz)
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
  char a[3] = {'a', 'b', 'c'};
  int n = vf_strlen(a);  // <- here
  CERASTES_CHECK(n == 3);
  (void)n;
  return 0;
}
