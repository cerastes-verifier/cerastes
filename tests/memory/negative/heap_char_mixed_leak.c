// expect: error leak @ L61
// mode: c23, c++20
// twin: tests/memory/heap_char_mixed_one_function.c
// Pins: 0075 item 16 (f): the counted block `q` of heap_char_mixed_one_function.c is not freed (the list is disposed): `leak` at the function's closing brace, one error; the owner side of the unit stays clean
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `leak` at the closing brace, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct lettered {
  CERASTES_OWNING struct lettered *next;
  CERASTES_OWNING char *val;
};

struct lettered *lettered_push(struct lettered *rest, int v)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct lettered *c = (struct lettered *)malloc(sizeof(struct lettered));
  if (c == NULL) {
    abort();
  }
  char *n = (char *)malloc(sizeof(char));
  if (n == NULL) {
    abort();
  }
  *n = 'a';
  (void)v;
  c->next = rest;
  c->val = n;
  return c;
}

void lettered_dispose(struct lettered *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
{
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    struct lettered *next = c->next;
    char *val = c->val;
    free(val);
    free(c);
    c = next;
  }
}

int mixed(int n, struct lettered *rest)
    CERASTES_REQUIRES(1 <= n && n <= 100 && (rest == NULL || cerastes_owns_block(rest)))
    CERASTES_ENSURES(r, r == 4 || r == -1)
{
  char *q = (char *)malloc(n);
  if (q == NULL) {
    lettered_dispose(rest);
    return -1;
  }
  q[0] = 4;
  struct lettered *c = lettered_push(rest, 5);
  int w = q[0];
  lettered_dispose(c);
  return w;
}  // <- here
