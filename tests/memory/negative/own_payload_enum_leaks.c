// expect: error leak @ L47
// mode: c23, c++20
// twin: tests/memory/own_payload_enum.c
// Pins: 0073 item 12 (the payload's token at a back edge): the dispose loop frees the node but not the an enumeration value: the object's token is held at the end of an iteration and no instance covers it: one `leak` at the body's closing brace
// Pre-registered from record 0073 item 12, one error at the body's closing brace . RESHAPED after the first run (a reshape, not a re-expectation: the cause and the categories are unchanged): the C++ front end warned `#550-D variable was set but never used` on the local the twin kept only for a `(void)` cast; the unused load and its cast are dropped (as own_nodes_shelf_entries_leak.c does), so every expected line is recomputed from the markers, before any run
#include <cerastes.h>
#include <stdlib.h>

enum color {
  RED,
  GREEN,
  BLUE
};

struct shade {
  CERASTES_OWNING struct shade *next;
  CERASTES_OWNING enum color *val;
};

struct shade *shade_push(struct shade *rest, int v)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct shade *c = (struct shade *)malloc(sizeof(struct shade));
  if (c == NULL) {
    abort();
  }
  enum color *n = (enum color *)malloc(sizeof(enum color));
  if (n == NULL) {
    abort();
  }
  *n = GREEN;
  (void)v;
  c->next = rest;
  c->val = n;
  return c;
}

void shade_dispose(struct shade *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
{
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    struct shade *next = c->next;
    free(c);
    c = next;
  }  // <- here
}
