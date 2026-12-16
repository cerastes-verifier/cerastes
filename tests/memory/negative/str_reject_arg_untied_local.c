// expect: rejected cerastes-string @ L30
// mode: c23, c++20
// twin: tests/memory/str_call_pointer_local.c
// Pins: 0075 item 6 (iv) and "Not built" (M8): a pointer local assigned in a branch is not tied to one buffer: cerastes cannot tell which buffer holds this string
// Pre-registered from record 0075 item 6 (iv) (Part B), before any run: rejected cerastes-string at the marked line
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

size_t f(int c)
{
  char a[4] = "abc";
  char b[4] = "xyz";
  const char *q = a;
  if (c != 0) {
    q = b;
  }
  return my_strlen(q);  // <- here
}
