// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/const_array_string_arg.c
// Pins: the tail from offset 2 of "hello" has 3 characters: claimed 2 fails the postcondition
// Pre-registered from record 0075 items 6 (iii) and 11 (c) (Part C2), before any run: postcondition at the marked line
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

size_t tail(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen(&S[2]);  // <- here
}

int main(void)
{
  size_t b = tail();
  (void)b;
  return 0;
}
