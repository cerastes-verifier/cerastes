#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

int counter(void)
{
  static int c = 0;
  if (c < 100) {
    c++;
  }
  return c;
}

void f(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  int a = counter();
  int b = counter();
  CERASTES_CHECK(a == b); // WRONG check
}
