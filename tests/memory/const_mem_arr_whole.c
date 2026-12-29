// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a whole-object `owns` over a structure that holds such an array, and the caller keeps the value of `id` by the `ensures`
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

static void refill(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s) && s->stock[0].id == cerastes_old(s->stock[0].id) && s->stock[0].count == 3)
{
  s->stock[0].count = 3;
  s->n = 1;
}

int main(void)
{
  struct shelf s = {{{5, 6}, {7, 8}}, 0};
  refill(&s);
  CERASTES_CHECK(s.stock[0].id == 5 && s.stock[0].count == 3);
  return (s.stock[0].id == 5) ? 0 : 1;
}
