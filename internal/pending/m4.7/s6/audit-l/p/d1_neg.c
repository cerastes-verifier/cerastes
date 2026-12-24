// attacks 2 and 6, negatives: every line marked F must be reported; nothing else
#include "base.h"

void spin_ret_drop(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      if (a == NULL) {
        CERASTES_UNFOLD(nodes(a));
      }
      return; /*F permission*/
    }
    i++;
  }
}

void spin_ret_extra(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      CERASTES_FOLD(nodes(NULL));
      return; /*F leak*/
    }
    i++;
  }
}

void spin_one_extra(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      CERASTES_FOLD(nodes(NULL));
      return; /*F leak*/
    }
    i++;
  }
}

void spin_one_drop(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      if (a == NULL) {
        CERASTES_UNFOLD(nodes(a));
      }
      return; /*F permission*/
    }
    i++;
  }
}

void spin_false(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      CERASTES_CHECK(false); /*F check*/
      return;
    }
    i++;
  }
  CERASTES_CHECK(false); /*F check*/
}

void caller_drop(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_nil();
  spin_ret_drop(a, b, 5);
  CERASTES_UNFOLD(nodes(a));
} /*F leak: the second unit of nodes(NULL)*/

void caller_too_many(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_nil();
  spin_ret_drop(a, b, 5);
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(a)); /*F permission*/
}

int count_wrong(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && nodes_count(a) == 0 && nodes_count(b) <= 5)
    CERASTES_ENSURES(r, nodes(a) && nodes(b) && nodes_count(b) == 0)
{
  (void)a; (void)b; return 0; /*F postcondition*/
}

void count_same_false(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a == b)
    CERASTES_ENSURES(nodes(a) && nodes(b) && nodes_count(a) == 1)
{
  (void)a;
  (void)b;
} /*F postcondition*/
