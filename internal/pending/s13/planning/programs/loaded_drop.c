#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void drop_second(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  if (n->next != NULL) {
    n->next->next = NULL;
  }
}
