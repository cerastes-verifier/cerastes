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
// 6 two sites
void sites2(struct shelf *s, struct record *x, struct record *y)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(x) && cerastes_owns_block(y) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(x) && cerastes_owns_block(y))
{
  struct entry *h = s->entries;
  if (h->rec == NULL) { abort(); }
  h->rec->id = 4;
  take2(s, x, y);
}
// 7 the swap: the new record goes in, the old one comes back
struct record *swap(struct shelf *s, struct record *x)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(x) && s->entries != NULL)
    CERASTES_ENSURES(q, cerastes_owns_block(s) && cerastes_owns_block(q))
{
  struct entry *h = s->entries;
  struct record *old = h->rec;
  h->rec = x;
  if (old == NULL) { abort(); }
  return old;
}
// 8 two holders
void holders(struct shelf *a, struct shelf *b, struct record *x)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && cerastes_owns_block(x) && a->entries != NULL && b->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b) && cerastes_owns_block(x))
{
  struct entry *h = a->entries;
  struct entry *k = b->entries;
  if (h->rec == NULL || k->rec == NULL) { abort(); }
  h->rec->id = 4;
  k->rec->id = 5;
  two(a, b, x);
}
// 9 the holder is the result; its first node's record is the parameter
struct shelf *wrap(struct record *x)
    CERASTES_REQUIRES(cerastes_owns_block(x))
    CERASTES_ENSURES(q, cerastes_owns_block(q))
{
  struct shelf *s = (struct shelf *)malloc(sizeof(struct shelf));
  struct entry *e = (struct entry *)malloc(sizeof(struct entry));
  if (s == NULL || e == NULL) { abort(); }
  e->next = NULL;
  e->rec = x;
  e->tag = NULL;
  s->entries = e;
  return s;
}
// 10 the taken-out record is the result
struct record *pop_rec(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(q, cerastes_owns_block(s) && cerastes_owns_block(q))
{
  struct entry *h = s->entries;
  struct record *r = h->rec;
  if (r == NULL) { abort(); }
  h->rec = NULL;
  return r;
}
// 11 two returns (a landing)
struct record *either(struct shelf *s, struct record *x, int c)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(x) && s->entries != NULL)
    CERASTES_ENSURES(q, cerastes_owns_block(s) && cerastes_owns_block(q))
{
  struct entry *h = s->entries;
  if (h->rec == NULL) { h->rec = x; struct record *y = (struct record *)malloc(sizeof(struct record)); if (y == NULL) { abort(); } y->id = 1; return y; }
  if (c > 0) { h->rec->id = 7; return x; }
  struct record *o = h->rec;
  h->rec = x;
  return o;
}
