// expect: verified
// expect: native-ok
// mode: c23
// c-only: `_Bool` is C's keyword
// Pins: record 0011 (6): a name is refused in the language in which it was measured to differ: `_Bool` is a macro of g++'s <stdbool.h> and a keyword in C.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>

int f(int x)
    CERASTES_REQUIRES(x == 1)
    CERASTES_ENSURES(r, r == 1)
{
  _Bool b = x;
  return b;  // <- fails
}

int main(void)
{
  return 0;
}
