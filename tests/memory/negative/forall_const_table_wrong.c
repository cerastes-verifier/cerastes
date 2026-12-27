// expect: error precondition @ L39
// expect: error precondition @ L44
// expect: error precondition @ L50
// mode: c23, c++20
// twin: tests/memory/forall_const_table.c
// Pins: records 0078 item 7 and 0082: one element of a `const` table breaks the quantified precondition: a `static const` array, an array member and a frozen local
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool ordered_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= p[i].y);
}

int upper(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(ordered_at, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  (void)n;
  return p[2].y;
}

static const struct P T[3] = {{1, 2}, {7, 4}, {5, 50}};

struct S {
  int n;
  struct P v[3];
};

static const struct S K = {3, {{1, 2}, {3, 4}, {5, 1}}};

void table(void)
{
  upper(T, 3);  // <- here
}

void member(void)
{
  upper(K.v, K.n);  // <- here
}

void local(void)
{
  const struct P t[3] = {{1, 2}, {7, 4}, {5, 50}};
  upper(t, 3);  // <- here
}
