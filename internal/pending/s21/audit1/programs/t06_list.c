#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

struct node { int v; struct node *next; };
int main(void)
{
  struct node *head = (struct node *)malloc(sizeof(struct node));
  if (head == NULL) { return 0; }
  head->v = 0; head->next = (struct node *)malloc(sizeof(struct node));
  struct node *n = head->next;
  if (n == NULL) { free(head); return 0; }
  n->v = 1; n->next = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { head->v = K[i]; n->v = head->v; i++; }
  free(n); free(head);
  return 0;
}
