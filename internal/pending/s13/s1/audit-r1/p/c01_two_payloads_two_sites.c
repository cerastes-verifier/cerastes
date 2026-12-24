#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *a; CERASTES_OWNING struct record *b; CERASTES_OWNING int *k; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes2(struct shelf *s, struct record *r, int *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r) && cerastes_owns_block(q)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r) && cerastes_owns_block(q)) { (void)s; (void)r; (void)q; }
void f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL) CERASTES_ENSURES(cerastes_owns_block(s))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct record *mr = m->a; if (mr == NULL) abort(); mr->id = 2;
  struct record *x = (struct record *)malloc(sizeof(struct record)); if (x == NULL) abort(); x->id = 1;
  int *q = (int *)malloc(sizeof(int)); if (q == NULL) abort(); *q = 5;
  takes2(s, x, q);
  free(x); free(q);
}
