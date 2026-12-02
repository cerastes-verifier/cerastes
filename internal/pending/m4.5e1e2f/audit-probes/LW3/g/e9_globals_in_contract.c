// LW3 item 1(e): two static globals of colliding types P (a[3]) and Q (a[2]) named in a function's contract (owns(gp), owns(gq)), a read across them, and a range formal of Q beside them
#include <cerastes.h>

struct P {
  int n;
  int a[3];
};

struct Q {
  int n;
  int a[2];
};

static struct P gp = {0, {0, 0, 4}};
static struct Q gq = {1, {2, 4}};

int f(struct Q *r)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(gq) && cerastes_owns_range(r, 2) && gp.a[2] == gq.a[1] && gq.a[1] == 4 && r[1].a[1] == 4)
    CERASTES_ENSURES(x, cerastes_owns(gp) && cerastes_owns(gq) && cerastes_owns_range(r, 2) && x == 8)
{
  return gp.a[2] + r[1].a[1];
}

int main(void)
{
  struct Q vq[2] = {{1, {2, 3}}, {4, {5, 4}}};
  int x = f(vq);
  CERASTES_CHECK(x == 8);
  return x - 8;
}
