// expect: error permission @ L101
// mode: c23, c++20
// twin: tests/memory/pred_addr_two.c
// Pins: hazard 6: two locals hold one list: the second dispose finds no instance
// Pre-registered from record 0076 item 17 before Part N2's code; an outcome is a prediction
// Smaller since M4.7 session 6: with a second list, a block that shadows `a` and two functions that count, this
// failing proof ran for 114 s in each mode. What stood beside the program, kept to show the larger form (the
// failing line keeps its number with it):
//
// void need_one(struct node **n)
//     CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 1)
//     CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 1)
// {
//   (void)n;
// }
//
// void need_two(struct node **n)
//     CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 2)
//     CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 2)
// {
//   (void)n;
// }
//
// and in `main`, among the statements on `a`:
//   struct node *b = NULL;  CERASTES_FOLD(nodes(b));
//   push(&b, 2);  push(&a, 3);
//   need_two(&a);  need_one(&b);
//   {
//     struct node *a = NULL;  CERASTES_FOLD(nodes(a));
//     push(&a, 4);  need_one(&a);  nodes_dispose(a);
//   }
//   need_two(&a);
//   nodes_dispose(b);   (after the failing line)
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

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  push(&a, 1);
  struct node *c = a;
  dispose_ref(&a);
  dispose_ref(&c);  // <- here
  return 0;
}
