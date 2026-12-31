// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/scalar/config_differ_ordinary_paste_underscore_name.c
// Pins: the twin of config_differ_ordinary_paste_underscore_name: the claim is false, so the accepted program is really verified as written.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#define FN(T, n) T##_##n
#include <string.h>

int FN(vec, size)(void)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int main(void)
    CERASTES_ENSURES(r, r == 8)
{
  return FN(vec, size)();  // <- fails
}
