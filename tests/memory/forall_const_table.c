// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: records 0078 item 7 and 0082: a quantified precondition over the members of a `const` table's range: a `static const` array of structures, one with a zero-filled element, an array member of a `static const` structure and a frozen local, each lent to the holder of the quantifier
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

static const struct P T[3] = {{1, 2}, {3, 4}, {5, 50}};
static const struct P Z[3] = {{1, 2}, {3, 4}};

struct S {
  int n;
  struct P v[3];
};

static const struct S K = {3, {{1, 2}, {3, 4}, {5, 50}}};

static int table(void)
    CERASTES_ENSURES(z, z == 0)
{
  int r = upper(T, 3);
  CERASTES_CHECK(r >= 0 && T[1].y == 4);
  return r < 0;
}

static int zero(void)
    CERASTES_ENSURES(z, z == 0)
{
  int r = upper(Z, 3);
  CERASTES_CHECK(r >= 0);
  return r < 0;
}

static int member(void)
    CERASTES_ENSURES(z, z == 0)
{
  int r = upper(K.v, K.n);
  CERASTES_CHECK(r >= 0);
  return r < 0;
}

static int local(void)
    CERASTES_ENSURES(z, z == 0)
{
  const struct P t[3] = {{1, 2}, {3, 4}, {5, 50}};
  int r = upper(t, 3);
  CERASTES_CHECK(r >= 0 && t[1].x == 3);
  return r < 0;
}

int main(void)
{
  int a = table();
  int b = zero();
  int c = member();
  int d = local();
  return a + b + c + d;
}
