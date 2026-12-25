#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; CERASTES_OWNING int *tag; };
void f(struct entry *n, struct record *r)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r))
    CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r)) {}
void m1(struct entry *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  if (n == NULL || n->rec == NULL) { abort(); }
  f(n, n->rec);  // M1
}
struct record *m2(struct entry *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(q, (n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(q))
{
  if (n == NULL) { abort(); }
  struct record *r = n->rec;
  if (r == NULL) { abort(); }
  return r;  // M2
}
