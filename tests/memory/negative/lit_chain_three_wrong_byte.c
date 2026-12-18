// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/lit_chain_three.c
// Pins: f's postcondition claims the byte g reads is 102 ('f') where the literal holds 101 ('e'): the claim fails at f's return
// Pre-registered from record 0075 items 8, 9 and 10 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int g(void)
    CERASTES_ENSURES(r, r == 101)
{
  return "Hello, world!"[1];
}

int f(void)
    CERASTES_ENSURES(r, r == 102)
{
  return g();  // <- here
}

int main(void)
{
  int c = f();
  (void)c;
  return 0;
}
