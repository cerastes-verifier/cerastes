// expect: error leak @ L40
// mode: c23, c++20
// twin: tests/memory/own_via_switch_loop_open.c
// Pins: the node is never freed
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `leak` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int count_one(int k)
    CERASTES_REQUIRES(0 <= k)
    CERASTES_ENSURES(r, 0 <= r)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 1;
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= c && c <= 1)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    switch (n->value) {
      case 1:
        c = 1;
        break;
      default:
        c = 0;
        break;
    }
    i = i + 1;
  }
  return c;
}  // <- here
