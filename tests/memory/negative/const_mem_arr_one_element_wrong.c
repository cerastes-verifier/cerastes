// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_one_element.c
// Pins: the same call without the clause `a->id == cerastes_old(a->id)`: the call writes the element, so the `id`s are not known after the loop (a function without a body and without the clause is refused: const_mem_arr_reject_bodyless.c)
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void sell_body(struct item *a)
    CERASTES_REQUIRES(cerastes_owns(*a) && a->count > 0)
    CERASTES_ENSURES(cerastes_owns(*a) && a->count == cerastes_old(a->count) - 1)
{
  a->count--;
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
  CERASTES_CHECK(stock[0].id == 10 && stock[2].id == 12);  // <- here
}

int main(void)
{
  with_body();
  return 0;
}
