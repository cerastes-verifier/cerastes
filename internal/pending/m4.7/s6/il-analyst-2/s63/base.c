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

void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL
                     && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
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

struct node *push_val(struct node *n, int v)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && nodes_count(r) == cerastes_old_value(nodes_count(n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  node->next = n;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  return node;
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

void set_null(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n))
{
}

/* the item-17 local outside a loop: the rows of a call over `&head`, of the cell's allocation and end */
void one_push(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  struct node *first = head;
  CERASTES_CHECK(nodes_count(first) == 1);
  dispose_ref(&head);
}

/* a predicate loop over a plain local: the rows of a predicate loop */
void loop_val(int k)
    CERASTES_REQUIRES(0 <= k && k < 1000)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && nodes_count(head) == i && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    head = push_val(head, i);
    ++i;
  }
  CERASTES_CHECK(nodes_count(head) == k);
  nodes_dispose(head);
}

/* a plain loop over an address-taken pointer local: how a cell is carried */
void loop_cell(int k)
    CERASTES_REQUIRES(0 <= k && k < 1000)
{
  struct node *p = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    set_null(&p);
    ++i;
  }
}

/* a parameter atom's place in a plain loop */
void loop_place(struct node **n, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && 0 <= k && k < 1000)
    CERASTES_ENSURES(cerastes_owns(*n))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    set_null(n);
    ++i;
  }
}

/* the contract rows of a function with `owns(*n) && nodes(*n)`: one call */
void fill_one(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n)
                     && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  push(n, v);
}

/* a predicate loop with a return: the shape of a landing */
struct node *loop_ret(int k)
    CERASTES_REQUIRES(0 <= k && k < 1000)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && nodes_count(head) == i && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      return head;
    }
    head = push_val(head, i);
    ++i;
  }
  return head;
}

/* a return of the address-taken local: the order of scope exit and postcondition rows */
struct node *ret_cell(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  return head;
}

/* a plain loop with a return over an address-taken local */
void loop_cell_ret(int k)
    CERASTES_REQUIRES(0 <= k && k < 1000)
{
  struct node *p = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    set_null(&p);
    if (i == 3) {
      return;
    }
    ++i;
  }
}

/* a plain loop with a return in a function holding owns(*n) */
void loop_place_ret(struct node **n, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && 0 <= k && k < 1000)
    CERASTES_ENSURES(cerastes_owns(*n))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    set_null(n);
    if (i == 3) {
      return;
    }
    ++i;
  }
}
