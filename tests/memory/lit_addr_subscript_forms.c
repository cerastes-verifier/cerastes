// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: &"abc"[n] as a string argument and as a pointer local's initializer at several constant offsets, the terminator's own index included (the empty string at offset 3), and `&"abc"[i]` for a variable i in a range read afterwards: each a pointer into the literal with the pointer's rows
// Pre-registered from record 0075 items 6 (i), 8 and 10 (part-c-vir.md 1.1: ElemAddr over the literal) (Part C1), before any run: verifies in both modes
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

size_t offsets(void)
    CERASTES_ENSURES(r, r == 3 + 2 + 1 + 0)
{
  return my_strlen(&"abc"[0]) + my_strlen(&"abc"[1]) + my_strlen(&"abc"[2]) + my_strlen(&"abc"[3]);
}

int through_local(void)
    CERASTES_ENSURES(r, r == 99)
{
  const char *p = &"abc"[2];
  return p[0];
}

int through_index(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, r >= 97 && r <= 99)
{
  const char *p = &"abc"[i];
  return p[0];
}
