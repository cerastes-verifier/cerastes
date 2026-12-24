// expect: error permission @ L37
// mode: c23, c++20
// twin: tests/memory/own_deep_payload_beside_site.c
// Pins: 0073 item 17 (C2, payloads) at the root with an `int *` payload: the first cell's integer is handed back beside the box that still holds it while the second cell is open: the payload's separation row before the root's fold
// Registered from audit F (S13), before any run of this program on a build with the row at the root; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  CERASTES_OWNING struct cell *next;
  CERASTES_OWNING int *data;
};

struct box {
  CERASTES_OWNING struct cell *head;
};

int *give_first_int(struct box *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out) && *out == 4)
{
  struct cell *h = s->head;
  struct cell *m = h->next;
  if (m == NULL) {
    abort();
  }
  int *e = m->data;
  if (e == NULL) {
    abort();
  }
  *e = 2;
  int *d = h->data;
  if (d == NULL) {
    abort();
  }
  *d = 4;
  return d;  // <- here
}
