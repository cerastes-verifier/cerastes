// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/own_block_site_return_in_loop.c
// Pins: 0071 item 6: a `return` in a loop after the list was dropped
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_drop(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
{
  CERASTES_INVARIANT(h == NULL || cerastes_owns_block(h))
  while (h != NULL) {
    struct node *next = h->next;
    free(h);
    h = next;
  }
}

void nodes_lose(struct node *h, int n)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && 0 <= n && n <= 10)
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  int i = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      nodes_drop(h);
      return;
    }
    i++;
  }
}
