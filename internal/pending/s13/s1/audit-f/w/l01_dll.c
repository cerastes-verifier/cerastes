#include <cerastes.h>
#include <stdlib.h>
struct dn { CERASTES_OWNING struct dn *next; struct dn *prev; int v; };
void td(struct dn *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void ins(struct dn *n, int v) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{ struct dn *m = n->next;
  struct dn *x = (struct dn *)malloc(sizeof(struct dn)); if (x == NULL) return;
  x->v = v; x->next = m; x->prev = n; n->next = x; if (m != NULL) m->prev = x;
}
void ins_bad(struct dn *n, int v) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{ struct dn *m = n->next;
  struct dn *x = (struct dn *)malloc(sizeof(struct dn)); if (x == NULL) return;
  x->v = v; x->next = m; n->next = x; if (m != NULL) m->prev = x;
}
