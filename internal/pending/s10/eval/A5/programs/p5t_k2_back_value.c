#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest))
    CERASTES_ENSURES(r, nodes(r) && r != NULL)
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
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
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
    CERASTES_ENSURES(cerastes_reads(*p))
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
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  CERASTES_KEEPS()
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    if (n->value == 2) {
      keepf(&n->value);
    }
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
