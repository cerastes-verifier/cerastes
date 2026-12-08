#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct node;
struct stack { CERASTES_OWNING CERASTES_REF_TO_UNINIT struct node *head; };
struct node { struct stack *owner; CERASTES_OWNING struct node *next; int value; };
void w0(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) { abort(); }
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) { abort(); }
  m->owner = s; m->next = NULL; m->value = 0;
  n->owner = s; n->next = m; n->value = 0;
  s->head = n;
  free(s->head);
  free(s);
}
