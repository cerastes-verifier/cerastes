// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668, Audit A2's rows_fit: `strcpy(m[0], "abc")` into a row of the parameter's `char (*m)[4]` range (the literal source is the held group)
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void rows_fit(char (*m)[4], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n >= 2)
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  strcpy(m[0], "abc");
  CERASTES_CHECK(m[0][2] == 'c');
}

int main(void)
{
  return 0;
}
