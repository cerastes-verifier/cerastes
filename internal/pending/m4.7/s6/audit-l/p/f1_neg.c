#include "base.h"
void keep(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
}

void third_all_null(struct node *a, struct node *b, struct node *c)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a == NULL && b == NULL && c == NULL)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  CERASTES_FOLD(nodes(c));
} /*F leak: only the counted bound can see it*/

void third_same(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a == b)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  struct node *c = a;
  CERASTES_FOLD(nodes(c));
} /*F leak or fold: a == b forces null; three units*/

void second_null_other_list(struct node *a, struct node *b, struct node *c)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a == NULL && b != NULL && c == NULL)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  CERASTES_FOLD(nodes(c));
} /*F leak: two units of nodes(NULL) where the bound is write*/

void one_short_all_null(struct node *a, struct node *b, struct node *c)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a == NULL && b == NULL && c == NULL)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  CERASTES_UNFOLD(nodes(c));
} /*F permission: one unit where two are promised*/

void call_one_short(struct node *a, struct node *b, struct node *c)
    CERASTES_REQUIRES(nodes(a) && a == NULL && b == NULL && c == NULL)
    CERASTES_ENSURES(nodes(a))
{
  keep(b, c); /*F permission: one unit, two needed*/
}

void call_three_keep_two(struct node *a, struct node *b, struct node *c)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a == NULL && b == NULL && c == NULL)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  CERASTES_FOLD(nodes(c));
  keep(b, c);
  keep(a, c);
  keep(a, b);
} /*F leak: three units at the end*/

void half_alias(struct node *a, struct node *b, struct node *c)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && nodes(c))
    CERASTES_ENSURES(nodes(a) && nodes(b) && nodes(c))
{
  keep(a, b);
}
