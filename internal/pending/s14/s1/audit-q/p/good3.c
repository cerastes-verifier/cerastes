#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; CERASTES_OWNING int *tag; };
void f(struct entry *n, struct record *r)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r))
    CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r)) {}
// 12 the literal NULL beside a site
void lit(struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(r))
{
  f(NULL, r);
}
// 13 the instance over a parameter, its node open
void open1(struct entry *n, struct record *r)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r))
    CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r))
{
  if (n != NULL && n->rec != NULL) { n->rec->id = 5; }
  f(n, r);
}
