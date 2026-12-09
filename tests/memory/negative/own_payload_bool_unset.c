// expect: error uninitialized @ L30
// mode: c23, c++20
// twin: tests/memory/own_payload_bool.c
// Pins: 0073 item 8 (the payload's rows: every cell has a value): `flagged_push` never writes the a `bool`: the fold on demand at the `return` reports that cell's flag row: one `uninitialized` at the `return`
// Pre-registered from record 0073 items 2 and 8, one error at the `return`, before any run
#include <cerastes.h>
#include <stdlib.h>

#include <stdbool.h>
struct flagged {
  CERASTES_OWNING struct flagged *next;
  CERASTES_OWNING bool *val;
};

struct flagged *flagged_push(struct flagged *rest, int v)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct flagged *c = (struct flagged *)malloc(sizeof(struct flagged));
  if (c == NULL) {
    abort();
  }
  bool *n = (bool *)malloc(sizeof(bool));
  if (n == NULL) {
    abort();
  }
  (void)v;
  c->next = rest;
  c->val = n;
  return c;  // <- here
}

void flagged_dispose(struct flagged *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
{
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    struct flagged *next = c->next;
    bool *val = c->val;
    free(val);
    free(c);
    c = next;
  }
}
