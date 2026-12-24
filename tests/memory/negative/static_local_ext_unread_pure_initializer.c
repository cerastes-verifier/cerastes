// expect: rejected cerastes-call_in_annotation @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_pure_calls_pure.c
// Pins: the body of a `pure` function that nothing applies names an internal function in the initializer of a local. Another file's `tick` calls `peek` back once, which runs `count` again: `CERASTES_CHECK(n == 3)` is false there
// Written for record 0076 item 8 (questions 834) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

void tick(void)
    CERASTES_ENSURES(1 == 1);

static int count(void)
    CERASTES_ENSURES(r, r == 3)
{
  static int n;
  n = 3;
  tick();
  CERASTES_CHECK(n == 3);
  int v = n;
  n = 0;
  return v;
}

[[cerastes::pure]] int peek(void)
{
  int (*f)(void) = count;  // <- here
  return f();
}

int main(void)
{
  return count() == 3 ? 0 : 1;
}
