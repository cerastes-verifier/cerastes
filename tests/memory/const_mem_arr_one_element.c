// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a function that takes one element, `cerastes_owns(*a)` with the clause `a->id == cerastes_old(a->id)`, called with `&stock[i]` in a loop, with a body and without one: the `id`s are known after the loop
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

void sell_one(struct item *a)
    CERASTES_REQUIRES(cerastes_owns(*a) && a->count > 0)
    CERASTES_ENSURES(cerastes_owns(*a) && a->count == cerastes_old(a->count) - 1 && a->id == cerastes_old(a->id));

static void sell_body(struct item *a)
    CERASTES_REQUIRES(cerastes_owns(*a) && a->count > 0)
    CERASTES_ENSURES(cerastes_owns(*a) && a->count == cerastes_old(a->count) - 1 && a->id == cerastes_old(a->id))
{
  a->count--;
}

static void without_body(void)
{
  struct item stock[3] = {{10, 5}, {11, 5}, {12, 5}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (i > 0 || stock[0].count == 5) && (i > 1 || stock[1].count == 5) && (i > 2 || stock[2].count == 5))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    sell_one(&stock[i]);
    i++;
  }
  CERASTES_CHECK(stock[0].id == 10 && stock[2].id == 12);
}

static void with_body(void)
{
  struct item stock[3] = {{10, 5}, {11, 5}, {12, 5}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (i > 0 || stock[0].count == 5) && (i > 1 || stock[1].count == 5) && (i > 2 || stock[2].count == 5))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    sell_body(&stock[i]);
    i++;
  }
  CERASTES_CHECK(stock[0].id == 10 && stock[2].id == 12);
}

int main(void)
{
  without_body();
  with_body();
  return 0;
}
