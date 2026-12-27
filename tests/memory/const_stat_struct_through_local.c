// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the address of a member of a `const` structure, held by a pointer local, is returned (`return p;`), stored in a structure's member (`t.q = p;`) and read through both (record 0078 item 9 as clarified: the pointer is a value and every use is paid in permission)
// From Audit G's probes rt06 and so01 (note 5a)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {4, 5};

struct holds {
  const int *q;
};

const int *first(void)
{
  const int *p = &P.x;
  return p;
}

static const int *same(const int *a)
    CERASTES_REQUIRES(cerastes_reads(*a))
    CERASTES_ENSURES(r, cerastes_reads(*a) && r == a)
{
  const int *p = a;
  return p;
}

int holder(void)
    CERASTES_ENSURES(r, r == 8)
{
  const int *k = &P.x;
  const int *r = same(k);
  struct holds t = {NULL};
  const int *p = &P.x;
  t.q = p;
  int v = *r;
  int w = *t.q;
  CERASTES_CHECK(v == 4 && w == 4);
  return v + w;
}

int main(void)
{
  int n = holder();
  CERASTES_CHECK(n == 8);
  return n - 8;
}
