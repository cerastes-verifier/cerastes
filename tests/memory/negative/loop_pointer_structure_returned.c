// expect: error permission @ L39
// expect: error permission @ L56
// mode: c23, c++20
// twin: tests/memory/loop_pointer_structure.c
// Pins: record 0086 item 10 (c): ordered only, returned and passed: `permission`, no `lifetime` (Audit C's B2)
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct N
{
  int x;
  int m[2];
};

struct K
{
  struct N *q;
};

static void sinkn(struct N *)
{
  (void)0;
}

struct N * f(struct N *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  struct N *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && p <= q && q <= p + n - 1)
  CERASTES_DECREASES(n - i)
  while (i < n - 1 && q < p + n - 1)
  {
    q++;
    i++;
  }
  return q;
}


void g(struct N *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  struct N *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && p <= q && q <= p + n - 1)
  CERASTES_DECREASES(n - i)
  while (i < n - 1 && q < p + n - 1)
  {
    q++;
    i++;
  }
  sinkn(q);
}
