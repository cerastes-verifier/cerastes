#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *a; CERASTES_OWNING struct record *b; CERASTES_OWNING int *k; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes2(struct shelf *s, struct record *r, int *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r) && cerastes_owns_block(q)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r) && cerastes_owns_block(q)) { (void)s; (void)r; (void)q; }
void f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct record *mr = m->a; if (mr == NULL) abort(); mr->id = 2;
  int *q = (int *)malloc(sizeof(int)); if (q == NULL) abort(); *q = 5;
  struct record *r = h->b; if (r == NULL) abort(); r->id = 1;
  takes2(s, r, q); /*ERR*/
  abort();
}
