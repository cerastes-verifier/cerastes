// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_place_list.c
// Pins: record 0038 item 7a with record 0076 item 16: `*n` is nulled just before the `return` inside the loop, so the list held through `*n` is not handed back there: that `return` alone reports `permission`
#include <cerastes.h>
#include <stddef.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

int seek(struct node **n, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(r, 0 <= r && r <= 3)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  [[maybe_unused]] struct node *h = *n;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && *n == h && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == k) {
      *n = NULL;
      return i;  // <- here
    }
    if (k < 0) {
      return 3;
    }
    i++;
  }
  return 0;
}
