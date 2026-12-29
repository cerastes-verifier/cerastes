// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (6): `#if __cpp_concepts >= 201907L` takes the same arm in every build and is read.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
#if __cpp_concepts >= 201907L
  return 1;  // <- fails
#else
  return 2;
#endif
}

int main()
{
  return f();
}
