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
void b1(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct entry *h = s->entries;
  int *t = h->tag;
  if (t == NULL) { abort(); }
  taki(s, t);  // B1 int payload
}
void b2(struct shelf *s, struct record *x)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(x) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(x))
{
  struct entry *h = s->entries;
  if (h->rec == NULL) { abort(); }
  struct record *r = h->rec;
  take2(s, x, r);  // B2 second site
}
int *b3(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(q, cerastes_owns_block(s) && cerastes_owns_block(q))
{
  struct entry *h = s->entries;
  int *t = h->tag;
  if (t == NULL) { abort(); }
  return t;  // B3 int at return
}
struct shelf *b4(struct record *x)
    CERASTES_REQUIRES(cerastes_owns_block(x))
    CERASTES_ENSURES(q, cerastes_owns_block(q) && cerastes_owns_block(x))
{
  struct shelf *s = (struct shelf *)malloc(sizeof(struct shelf));
  struct entry *e = (struct entry *)malloc(sizeof(struct entry));
  if (s == NULL || e == NULL) { abort(); }
  e->next = NULL;
  e->rec = x;
  e->tag = NULL;
  s->entries = e;
  return s;  // B4 the parameter is the site, the holder the result
}
void b5(struct shelf *a, struct shelf *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->entries != NULL && b->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b))
{
  struct entry *k = b->entries;
  if (k->rec == NULL) { abort(); }
  struct record *r = k->rec;
  two(a, b, r);  // B5 the second holder's record
}
