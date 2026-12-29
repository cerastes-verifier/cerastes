// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a structure that holds such an array and is `const` as a whole, a local and a global: its elements are read and lent
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct shelf {
  struct item stock[2];
  int n;
};

static const struct shelf cg = {{{1, 2}, {3, 4}}, 7};

static int first(const struct shelf *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(r, cerastes_reads(*s) && r == s->stock[0].id)
{
  return s->stock[0].id;
}

int main(void)
{
  const struct shelf s = {{{1, 2}, {3, 4}}, 5};
  CERASTES_CHECK(s.stock[1].count == 4 && s.n == 5);
  int r = first(&s);
  (void)r;
  int k = cg.stock[0].id;
  if (k == 0) { return 1; }
  CERASTES_CHECK(r == 1 && cg.stock[1].id == 3 && cg.n == 7);
  return 0;
}
