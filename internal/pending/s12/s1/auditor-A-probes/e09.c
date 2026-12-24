#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack {
  CERASTES_OWNING struct node *head;
};
int stack_clear_one(struct stack *s)
    RQ(cerastes_owns_block(s))
    EN(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  s->head = NULL;
  INV(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
    if (n != NULL) {
      return 0;
    }
  }
  return 0;
}
