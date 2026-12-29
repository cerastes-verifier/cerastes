// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/scalar/config_differ_ordinary_test_macro.c
// Pins: the twin of config_differ_ordinary_test_macro: the claim is false, so the accepted program is really verified as written.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <stdlib.h>

#define TEST(suite, name) static int suite##_##name(void)

TEST(list, empty)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

int main(void)
    CERASTES_ENSURES(r, r == 2)
{
  return list_empty();  // <- fails
}
