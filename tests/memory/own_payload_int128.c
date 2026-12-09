// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 1 (a payload is one integer type: `__int128` is one, the widest; Re-read PL should-fix 1, probe pp/k8.c): a node `n` with a link and an owning `__int128 *` payload `p`: `mk` writes the 128-bit object and returns the node folded, `dispose` frees the payload and the node by recursion; the fold's payload rows run over the one 128-bit cell
// Pre-registered from record 0073 item 1 and the auditor's probe pp/k8.c (verifies), before any run; verifies in both modes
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
  *q = (__int128)0;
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
