#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
static struct stack g = { NULL };

int main(void)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    return 0;
  }
  m->next = NULL;
  m->value = 1;
  g.head = m;
  struct node *n = g.head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n = n->next;
  }
  g.head = NULL;
  return n == NULL ? 0 : 1;
}
