// attacks 2 and 6, positives: a contract with two instances beside loops and landings
#include "base.h"

void spin_ret(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      return;
    }
    i++;
  }
}

void spin_one(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      return;
    }
    i++;
  }
}

void spin_none(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      return;
    }
    i++;
  }
}

void caller(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_nil();
  spin_ret(a, b, 5);
  spin_one(a, a, 5);
  spin_none(b, a, 5);
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(a));
}

int count_two(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && nodes_count(a) == 0 && nodes_count(b) <= 5)
    CERASTES_ENSURES(r, nodes(a) && nodes(b) && nodes_count(a) == cerastes_old_value(nodes_count(a)) && nodes_count(b) == cerastes_old_value(nodes_count(b)) && r == 0)
{
  (void)a; (void)b; return 0;
}
