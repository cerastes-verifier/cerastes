// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a const char array as a string argument (the whole array, and a pointer into it at a constant offset: &S[2]); the lent share is a quarter of the group's write / 2
// Pre-registered from record 0075 items 6 (iii) and 11 (c) (Part C2), before any run: verifies in both modes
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

size_t whole(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(S);
}

size_t tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(&S[2]);
}

int main(void)
{
  size_t a = whole();
  size_t b = tail();
  CERASTES_CHECK(a == 5 && b == 3);
  (void)a;
  (void)b;
  return 0;
}
