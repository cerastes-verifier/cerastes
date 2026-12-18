// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/verifast/strlen.c
// Pins: strlen.c, an off-by-one `ensures`: the result is claimed to be `cerastes_strlen(s) + 1`, and `main`'s check follows the false contract (14), so the one error is the callee's `postcondition` at its `return` (the loop exits at the terminator, `i == cerastes_strlen(s)`)
// Pre-registered from the port's own claims (record 0075 Part P), before any run: postcondition at the marked line; main's check holds under the contract it is given
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int vf_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= INT_MAX)
    CERASTES_ENSURES(r, cerastes_string(s) && 0 <= r && (size_t)r == cerastes_strlen(s) + 1)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (size_t)i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - (size_t)i)
  for (;; i++) {
    if (s[i] == 0) {
      break;
    }
  }
  return i;  // <- here
}

int main(void)
{
  int n = vf_strlen("Hello, world!");
  CERASTES_CHECK(n == 14);
  (void)n;
  return 0;
}
