// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a copy, a by-value argument and a by-value return of a `const` structure: the copy is writable and the object is not
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

static int first(struct point p)
    CERASTES_REQUIRES(0 <= p.x && p.x <= 100)
    CERASTES_ENSURES(r, r == p.x)
{
  p.y = 0;
  return p.x;
}

static struct point make(void)
    CERASTES_ENSURES(r, r.x == 3 && r.y == 4)
{
  return P;
}

int main(void)
{
  struct point q = P;
  q.x = 9;
  int a = first(P);
  struct point m = make();
  CERASTES_CHECK(q.x == 9 && q.y == 4 && P.x == 3 && a == 3 && m.y == 4);
  return (q.x - 9) + (m.y - 4) + (a - 3);
}
