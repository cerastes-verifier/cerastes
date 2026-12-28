// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/const_mem_two_atoms.c
// Pins: one local passed for an `owns` and a `reads` atom
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct k {
  const int v;
};

static int two(struct k *a, struct k *b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b) && 0 <= a->v && a->v <= 100 && 0 <= b->v && b->v <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*a) && cerastes_owns(*b) && a->v == cerastes_old(a->v) && b->v == cerastes_old(b->v) && r == a->v + b->v)
{
  CERASTES_CHECK(a != b);
  return a->v + b->v;
}

static int mixed(struct k *a, const struct k *b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_reads(*b) && 0 <= a->v && a->v <= 100 && 0 <= b->v && b->v <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*a) && cerastes_reads(*b) && a->v == cerastes_old(a->v) && r == a->v + b->v)
{
  CERASTES_CHECK(a != b);
  return a->v + b->v;
}

int main(void)
{
  struct k x = {1};
  struct k y = {2};
  int s = two(&x, &y);
  int t = mixed(&x, &x);  // <- here
  CERASTES_CHECK(s == 3 && t == 3 && x.v == 1);
  if (s != 3 || t != 3 || x.v != 1) {
    return 1;
  }
  return 0;  // end
}
