#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; CERASTES_OWNING int *tag; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void take(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) {}
void take2(struct shelf *s, struct record *r, struct record *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r) && cerastes_owns_block(q))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r) && cerastes_owns_block(q)) {}
void taki(struct shelf *s, int *t)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(t)) {}
void two(struct shelf *a, struct shelf *b, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b) && cerastes_owns_block(r)) {}
struct record *l1(struct shelf *s, struct record *x, int c)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(x) && s->entries != NULL)
    CERASTES_ENSURES(q, cerastes_owns_block(s) && cerastes_owns_block(q))
{
  struct entry *h = s->entries;
  if (h->rec == NULL) { abort(); }
  if (c > 0) { return x; }
  free(x);
  return h->rec;  // L1 the landing of a second return
}
struct record *l2(struct shelf *s, int n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(q, cerastes_owns_block(s) && cerastes_owns_block(q))
{
  struct entry *h = s->entries;
  if (h->rec == NULL) { abort(); }
  struct record *r = h->rec;
  int i = 0;
  CERASTES_INVARIANT(i >= 0)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) { return r; }  // L2 a return inside a loop
    i = i + 1;
  }
  abort();
}
void l3(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct entry *h = s->entries;
  if (h->rec == NULL) { abort(); }
  struct record *r = h->rec;
  take(s, r);  // L3 the expression itself as the argument
}
