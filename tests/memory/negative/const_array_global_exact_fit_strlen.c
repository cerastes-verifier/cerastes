// expect: error out-of-bounds @ L26
// mode: c23
// c-only: an exact-fit string initializer is C only
// twin: tests/memory/const_array_global_exact_fit.c
// Pins: C only: strlen of the exact-fit X[3] = "abc": no zero cell is held, so the string parameter's precondition (a terminator within the block) fails at the call
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: the unterminated buffer's error at the marked line (category from the mutable analog: calibrate)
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

static const char X[3] = "abc";

size_t x_len(void)
{
  return my_strlen(X);  // <- here
}

int main(void)
{
  size_t a = x_len();
  (void)a;
  return 0;
}
