// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23, c++20
// twin: tests/memory/static_local_ext_pure_calls_pure.c
// Pins: the body of a `pure` function that nothing applies changes a global through the initializer of a local (`int* p = &g;`). Another file's `tick` calls `bump`: `CERASTES_CHECK(g == 1)` verified where `g` is 2
// Written for record 0076 item 8 (questions 834) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

static int g = 1;

void tick(void)
    CERASTES_ENSURES(1 == 1);

[[cerastes::pure]] int bump(void)
{
  int* p = &g;  // <- here
  ++*p;
  return *p;
}

int main(void)
{
  g = 1;
  tick();
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}
