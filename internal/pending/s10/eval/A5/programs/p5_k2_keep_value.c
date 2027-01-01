#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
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

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && nodes_count(r) == cerastes_old_value(nodes_count(rest)) + 1)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;
}

void nodes_free_all(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}

static const int *kept;

void keepf(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
#ifndef __CERASTES__
{ kept = p; }
#else
;
#endif

int read_kept(void)
    CERASTES_REQUIRES(true)
#ifndef __CERASTES__
{ return kept != NULL ? *kept : 0; }
#else
;
#endif

int walk(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head))
{
  struct node *n = head;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS()
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    keepf(&n->value);
    n = n->next;
  }
  return 0;
}

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  struct node *b = nodes_cons(a, 1);
  struct node *c = nodes_cons(b, 2);
  walk(c);
  nodes_free_all(c);
  (void)read_kept();
  return 0;
}
