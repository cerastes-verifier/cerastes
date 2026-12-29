// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6): a program that defines `INT_MAX` itself and reads no header that does: the definition is the program's, and pasting it is read as written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>

#define INT_MAX 5
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int v_5 = 1;
  return CAT(v_, INT_MAX);  // <- fails
}

int main(void)
{
  return f();
}
