// expect: error check @ L74
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_list_node.c
// Pins: `check(false)` behind the call that frees the list
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  const int val;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

static struct stack *create(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head == NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

static void push(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  *(int *)&n->val = v;
  int stored = n->val;
  CERASTES_CHECK(stored == v);
  (void)stored;
  s->head = n;
}

static int dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
  struct node *n = s->head;
  int positive = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= positive && positive <= 100)
  while (n != NULL) {
    if (n->val > 0 && positive < 100) {
      positive++;
    }
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
  return positive;
}

int main(void)
{
  struct stack *s = create();
  push(s, 5);
  push(s, -1);
  int k = dispose(s);
  if (k != 1) {
    return 1;
  }
  CERASTES_CHECK(false);  // <- here
  return 0;  // end
}
