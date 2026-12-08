// expect: error leak @ L86
// mode: c23, c++20
// twin: tests/memory/own_list_site_handover_after_loop.c
// Pins: 0071 item 8 (the D7 re-read): `g2` after its two loops has ended allocates a stack and does not hand it over (the call removed): the block site and `s->head`'s list are held at the function's end rows: `leak` at the closing brace of `g2`
// Pre-registered from record 0071 item 12 (the leak rows), before any run; one error: `leak` at the closing brace of `g2` (UNSURE: that the block and the list leak print once, as own_list_site_plain_over_list_dropped.c's one leak)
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
