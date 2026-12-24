#include "base.h"
void k(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && nodes_count(b) == 2)
    CERASTES_ENSURES(nodes(a) && nodes(b) && nodes_count(b) == 2 && nodes_count(a) == cerastes_old_value(nodes_count(a)))
{
  CERASTES_CHECK(nodes_count(b) == 2);
  CERASTES_CHECK(a != b);
  CERASTES_UNFOLD(nodes(a));
  CERASTES_FOLD(nodes(a));
  CERASTES_CHECK(nodes_count(b) == 2);
  CERASTES_CHECK(nodes_count(b) == 3); /*F check*/
}

void k2(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && nodes_count(b) == 0 && nodes_count(a) == 0)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  CERASTES_CHECK(a == NULL);
  CERASTES_CHECK(b == NULL);
  CERASTES_CHECK(false); /*F check*/
}

void k3(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && nodes_count(b) == 1 && nodes_count(a) == 1)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  CERASTES_CHECK(a != NULL);
  CERASTES_CHECK(false); /*F check*/
}
