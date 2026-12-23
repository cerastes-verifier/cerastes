// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 (D5): a list node holds a callback; the list is pushed to, walked by recursion and disposed, each call behind its own test; a null callback is a legal node
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int twice(int x)
{
  return x <= INT_MAX / 2 && x >= INT_MIN / 2 ? 2 * x : x;
}

struct node {
  CERASTES_OWNING struct node *next;
  fn_t *cb;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head == NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

void push(struct stack *s, fn_t *cb)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->cb = cb;
  s->head = n;
}

int run_all(struct node *n, int x)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return x;
  }
  int y = x;
  if (n->cb != NULL) {
    y = n->cb(x);
  }
  int r = run_all(n->next, y);
  return r;
}

void stack_dispose(struct stack *s, int x)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  int acc = x;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->cb != NULL) {
      acc = n->cb(acc);
    }
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}

int main(void)
{
  struct stack *s = create_stack();
  push(s, inc);
  push(s, NULL);
  push(s, twice);
  stack_dispose(s, 1);
  return 0;
}
