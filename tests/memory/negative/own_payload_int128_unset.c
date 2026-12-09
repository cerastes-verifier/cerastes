// expect: error uninitialized @ L30
// mode: c23, c++20
// twin: tests/memory/own_payload_int128.c
// Pins: 0073 items 1 and 8 (every cell of the payload has a value, a 128-bit cell included): `*q = (__int128)0` is never written: the fold on demand at the `return` of `mk` reports that cell's flag row: one `uninitialized` at the `return`
// Pre-registered from record 0073 items 1 and 8 and Re-read PL should-fix 1, before any run; one error at the `return` (UNSURE: that no second error follows)
#include <cerastes.h>
#include <stdlib.h>

struct n {
  CERASTES_OWNING struct n *next;
  CERASTES_OWNING __int128 *p;
  int k;
};

struct n *mk(struct n *rest)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct n *a = (struct n *)malloc(sizeof(struct n));
  if (a == NULL) {
    abort();
  }
  __int128 *q = (__int128 *)malloc(sizeof(__int128));
  if (q == NULL) {
    abort();
  }
  a->next = rest;
  a->p = q;
  a->k = 1;
  return a;  // <- here
}

void dispose(struct n *a)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
{
  if (a != NULL) {
    struct n *nx = a->next;
    __int128 *q = a->p;
    free(q);
    free(a);
    dispose(nx);
  }
}
