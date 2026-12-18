// expect: error postcondition @ L27
// mode: c23, c++20
// twin: tests/memory/const_array_pointer_local_string.c
// Pins: the length through the pointer local claimed to be 4 fails the postcondition
// Pre-registered from record 0075 items 6 (iv) and 11 (c) (Part C2), before any run: postcondition at the marked line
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

static const char S[] = "hello";

size_t via_local(void)
    CERASTES_ENSURES(r, r == 4)
{
  const char *p = S;
  return my_strlen(p);  // <- here
}

int main(void)
{
  size_t n = via_local();
  (void)n;
  return 0;
}
