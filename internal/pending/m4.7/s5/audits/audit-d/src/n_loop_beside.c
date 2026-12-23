// mode: c23, c++20
#include <cerastes.h>
#include <cerastes.h>
#include <limits.h>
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

typedef bool int_predicate(int x);
void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = *n;
  node->next = first;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  *n = node;
}

void nodes_filter(struct node **n, int_predicate *p)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && p != NULL)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) <= cerastes_old_value(nodes_count(*n)))
    CERASTES_DECREASES(nodes_count(*n))
{
  struct node *node = *n;
  if (node != NULL) {
    CERASTES_UNFOLD(nodes(node));
    bool keep = p(node->value);
    if (keep) {
      nodes_filter(&node->next, p);
      CERASTES_FOLD(nodes(node));
    } else {
      struct node *next = node->next;
      free(node);
      *n = next;
      nodes_filter(n, p);
    }
  }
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

void dispose_ref(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  struct node *first = *n;
  nodes_dispose(first);
  *n = NULL;
}

bool neq_20(int x)
{
  return x != 20;
}

struct node *create_list(void)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 0)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *drop_first(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) <= cerastes_old_value(nodes_count(n)))
{
  CERASTES_UNFOLD(nodes(n));
  if (n == NULL) {
    CERASTES_FOLD(nodes(NULL));
    return NULL;
  }
  struct node *next = n->next;
  free(n);
  return next;
}
struct node *push_front(struct node *n, int v)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(n)) + 1)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = n;
  m->value = v;
  CERASTES_FOLD(nodes(m));
  return m;
}
struct node *build(int k)
    CERASTES_REQUIRES(0 <= k && k < 100)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *list = NULL;
  CERASTES_FOLD(nodes(list));
  int i = 0;
  CERASTES_INVARIANT(nodes(list) && nodes_count(list) == i && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    list = push_front(list, i);
    i++;
  }
  return list;
}
int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  struct node *list = NULL;
  CERASTES_FOLD(nodes(list));
  int i = 0;
  CERASTES_INVARIANT(nodes(list) && nodes_count(list) == i && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    list = push_front(list, i);
    i++;
  }
  nodes_dispose(list);
  push(&head, 7);
  nodes_dispose(head);
  return 0;
}
