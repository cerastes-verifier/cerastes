// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 'Loops' (the D7 re-read, the `ensures` side of a call in a loop): `create_stack`'s `ensures` holds a result site with a list; the loop's iteration takes the stack, walks and frees its list through the loaded head `s->head` and frees the stack: nothing is held at the back edge; the refusal of a site hand-over inside a loop (own_list_reject_loop_site_handover.c) does not touch a result site
// Pre-registered from the D7 re-read probe c4_create_walk_loop.c (verified), before any run in the tests tree; verifies in both modes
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
struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}
void consume(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
void g(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct stack *s = create_stack();
    struct node *n = s->head;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      struct node *next = n->next;
      free(n);
      n = next;
    }
    free(s);
    i++;
  }
}
