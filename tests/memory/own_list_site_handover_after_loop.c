// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 'Loops' (the D7 re-read, the refusal's depth accounting; the refusal of own_list_reject_loop_site_handover.c): a hand-over of a block site whose closure covers a list leaf (`stack_dispose(s)`, `take(n)`) OUTSIDE every loop verifies: after one loop has ended (`g2`: a `while` and a `do ... while` end before the call), inside a `do ... while (0)` (`g`: not a loop), with no loop at all (`g3`), and in a function that has a loop elsewhere (`h`); the refusal counts only the loops AROUND the call
// Pre-registered from the D7 re-read probes a7_outside.c (g, g2, g3 verified) and b8_node_site.c's callee, before any run in the tests tree; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}

int stack_dispose_r(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, r == 0)
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
  return 0;
}
void h(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 2) {
      return;
    }
    i++;
  }
}
void g(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  do {
    stack_dispose(s);
  } while (0);
}
void g2(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  CERASTES_INVARIANT(0 <= i && i <= 6)
  CERASTES_DECREASES(6 - i)
  do {
    i++;
  } while (i < 6);
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  stack_dispose(s);
}
void g3(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  stack_dispose(s);
}

void take(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
{
  struct node *m = n->next;
  free(n);
  CERASTES_INVARIANT(m == NULL || cerastes_owns_block(m))
  while (m != NULL) {
    struct node *next = m->next;
    free(m);
    m = next;
  }
}

void g4(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = i;
  take(n);
}
