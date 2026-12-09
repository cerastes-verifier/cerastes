// expect: error uninitialized @ L29
// mode: c23, c++20
// twin: tests/memory/own_payload_int.c
// Pins: 0073 item 8 (the payload's rows: every cell has a value): `cell_push` never writes the an `int`: the fold on demand at the `return` reports that cell's flag row: one `uninitialized` at the `return`
// Pre-registered from record 0073 items 2 and 8, one error at the `return`, before any run
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  CERASTES_OWNING struct cell *next;
  CERASTES_OWNING int *val;
};

struct cell *cell_push(struct cell *rest, int v)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  int *n = (int *)malloc(sizeof(int));
  if (n == NULL) {
    abort();
  }
  (void)v;
  c->next = rest;
  c->val = n;
  return c;  // <- here
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
{
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    struct cell *next = c->next;
    int *val = c->val;
    free(val);
    free(c);
    c = next;
  }
}
