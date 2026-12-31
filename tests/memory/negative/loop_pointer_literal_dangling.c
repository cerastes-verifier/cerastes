// expect: error lifetime @ L35
// expect: error lifetime @ L52
// mode: c23
// c-only: a compound literal is not C++
// twin: tests/memory/loop_pointer_literal.c
// Pins: record 0086 item 10 (c): a structure literal holding a pointer to an ended object, passed and returned
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct H
{
  int *q;
};

void sinks(struct H)
{
  (void)0;
}

void pass(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int x = 0;
    q = &x;
    i = i + 1;
  }
  sinks((struct H){q});
}

struct H give(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int x = 0;
    q = &x;
    i = i + 1;
  }
  return (struct H){q};
}
