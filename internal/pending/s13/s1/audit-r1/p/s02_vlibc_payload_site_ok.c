#include <vlibc/stdlib.h>
#include <cerastes.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takev(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_vlibc_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_vlibc_block(r)) { (void)s; (void)r; }
void f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  m->next = NULL; h->rec = NULL;
  struct record *r = (struct record *)vlibc_malloc(sizeof *r); if (r == NULL) abort(); r->id = 1;
  takev(s, r);
  abort();
}
