// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local tied to K by its initializer (const char *p = S) passed as a string: item 6 (iv)'s tie, StrRoot::Array over GlobalAddr(S)
// Pre-registered from record 0075 items 6 (iv) and 11 (c) (S61's ro_strlen_local_ok) (Part C2), before any run: verifies in both modes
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
    CERASTES_ENSURES(r, r == 5)
{
  const char *p = S;
  return my_strlen(p);
}

int main(void)
{
  size_t n = via_local();
  CERASTES_CHECK(n == 5);
  (void)n;
  return 0;
}
