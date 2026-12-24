// attack 1, negatives: every line marked F must be reported; nothing else
#include "base.h"

void keep(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
}

void one_unit_same_var(void)
{
  struct node *a = nodes_nil();
  keep(a, a); /*F permission*/
  CERASTES_UNFOLD(nodes(a));
}

void one_unit_two_copies(void)
{
  struct node *a = nodes_nil();
  struct node *c = a;
  keep(a, c); /*F permission*/
  CERASTES_UNFOLD(nodes(a));
}

void one_unit_null_written(void)
{
  CERASTES_FOLD(nodes(NULL));
  keep(NULL, NULL); /*F permission*/
  struct node *z = NULL;
  CERASTES_UNFOLD(nodes(z));
}

void same_nonnull(void)
{
  struct node *e = nodes_nil();
  struct node *x = nodes_cons(e, 1);
  keep(x, x); /*F permission*/
  nodes_dispose(x);
}

void same_nonnull_copy(void)
{
  struct node *e = nodes_nil();
  struct node *x = nodes_cons(e, 1);
  struct node *y = x;
  keep(x, y); /*F permission*/
  nodes_dispose(x);
}

void same_unknown(struct node *x)
    CERASTES_REQUIRES(nodes(x))
    CERASTES_ENSURES(nodes(x))
{
  keep(x, x); /*F permission*/
}

void later_not_held(struct node *x, struct node *y)
    CERASTES_REQUIRES(nodes(x))
    CERASTES_ENSURES(nodes(x))
{
  keep(x, y); /*F permission*/
}

void earlier_not_held(struct node *x, struct node *y)
    CERASTES_REQUIRES(nodes(y))
    CERASTES_ENSURES(nodes(y))
{
  keep(x, y); /*F permission*/
}

struct node *ret_same(struct node *a)
    CERASTES_REQUIRES(nodes(a))
    CERASTES_ENSURES(r, nodes(a) && nodes(r))
{
  return a; /*F permission*/
}

struct node *ret_same_null_one_unit(struct node *a)
    CERASTES_REQUIRES(nodes(a) && a == NULL)
    CERASTES_ENSURES(r, nodes(a) && nodes(r))
{
  return a; /*F permission*/
}

void keep_drop_one(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  if (a == NULL) {
    CERASTES_UNFOLD(nodes(a));
  }
} /*F permission: when a == NULL one unit of nodes(NULL) is gone (b may be null too, or not)*/

void keep_extra_null(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  CERASTES_FOLD(nodes(NULL));
} /*F leak: a third nodes(NULL) when a or b is null */

void keep_extra_null_distinct(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != NULL && b != NULL)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  CERASTES_FOLD(nodes(NULL));
} /*F leak: nodes(NULL) held, handed to nobody */

void keep_false_start(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  CERASTES_CHECK(false); /*F check*/
}

void keep_false_same(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a == b)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  CERASTES_CHECK(a == NULL);
  CERASTES_CHECK(false); /*F check*/
}

void keep_false_end(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  keep(a, b);
  CERASTES_CHECK(false); /*F check*/
}
