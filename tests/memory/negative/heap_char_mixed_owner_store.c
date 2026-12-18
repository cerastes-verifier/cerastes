// expect: error permission @ L61
// mode: c23, c++20
// twin: tests/memory/heap_char_mixed_two_functions.c
// Pins: 0075 item 16 (f) (D-H1's row, in the mixed unit): the one-object owner `val` receives the start of a COUNTED block (`malloc(n)`): `permission` at the store ("owning ... receives the start of an array: an owner holds one object (an owner of an array: M8)"), one error, while `lettered_push`'s one-object owner in the same unit verifies; the same row as own_payload_reject_string.c
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `permission` at the marked line, one error; UNSURE: a second error at the `return l` (the fold of a payload that is not one object)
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

struct lettered *lettered_wide(struct lettered *rest, int n)
    CERASTES_REQUIRES((rest == NULL || cerastes_owns_block(rest)) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct lettered *l = (struct lettered *)malloc(sizeof(struct lettered));
  if (l == NULL) {
    abort();
  }
  l->next = rest;
  char *p = (char *)malloc(n);
  if (p == NULL) {
    abort();
  }
  p[0] = 0;
  l->val = p;  // <- here
  return l;
}
