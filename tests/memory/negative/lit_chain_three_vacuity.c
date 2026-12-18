// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/lit_chain_three.c
// Pins: vacuity of the chain's rows (s61_b_chain_vacuity_fail): CERASTES_CHECK(false) at the end of main must fail with the literal's atom held through f and g
// Pre-registered from record 0075 items 8 and 9 (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int g(void)
{
  return "Hello, world!"[1];
}

int f(void)
{
  return g();
}

int main(void)
{
  int c = f();
  (void)c;
  CERASTES_CHECK(false);  // <- here
  return 0;
}
