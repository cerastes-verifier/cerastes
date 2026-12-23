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
struct node **ident(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(r, cerastes_owns(*n) && nodes(*n) && r == n)
{
  return n;
}
int clear_ret(struct node **q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && *q == NULL && r == 0)
{
  *q = NULL;
  return 0;
}
int is_null(struct node *a, int b)
    CERASTES_ENSURES(r, r == (a == NULL ? 1 : 0))
{
  return a == NULL ? 1 : 0;
}
int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  struct node **pp = ident(&head);
  struct node *old = head;
  int r = is_null(head, clear_ret(pp));
  CERASTES_CHECK(r == 0); /* false with right-to-left argument evaluation: MUST FAIL or be refused */
  nodes_dispose(old);
  return 0;
}
