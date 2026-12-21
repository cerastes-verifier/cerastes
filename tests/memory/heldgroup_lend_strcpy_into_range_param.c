// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (design g8): `strcpy(m, "abc")` into a range parameter `m`, the literal being the held group
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(char *m, int n)
    CERASTES_REQUIRES(4 <= n && cerastes_owns_range(m, n))
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  strcpy(m, "abc");
  CERASTES_CHECK(m[2] == 'c');
}

int main(void)
{
  return 0;
}
