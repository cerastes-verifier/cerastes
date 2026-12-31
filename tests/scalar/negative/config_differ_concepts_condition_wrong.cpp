// expect: error postcondition @ L12
// mode: c++20
// twin: tests/scalar/config_differ_concepts_condition.cpp
// Pins: the twin of config_differ_concepts_condition: one change makes the claim false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 2)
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
