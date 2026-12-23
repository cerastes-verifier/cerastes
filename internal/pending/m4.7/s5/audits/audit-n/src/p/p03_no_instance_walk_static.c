// probe p03_no_instance_walk_static
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct holder {
  struct node *head;
  int tag;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}


typedef bool int_predicate(int x);

int tick(void)
{
  static int s = 0;
  if (s < 100) {
    s++;
  }
  return s;
}

void walk(int_predicate *p)
    CERASTES_REQUIRES(p != NULL)
{
  bool k = p(1);
  (void)k;
}

void outer(int_predicate *p)
    CERASTES_REQUIRES(p != NULL)
{
  int a = tick();
  walk(p);
  int b = tick();
  CERASTES_CHECK(a >= 100 || b == a + 1); // WRONG check: a foreign function behind p may call tick()
}
