#include <vlibc/stdlib.h>
#include <cerastes.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
void take(struct entry *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void f(void)
{ struct entry *a = (struct entry *)malloc(sizeof *a); struct record *r = (struct record *)vlibc_malloc(sizeof *r);
  if (a == NULL || r == NULL) abort();
  a->next = NULL; a->rec = r; r->id = 1;
  take(a);
  abort();
}
struct entry *g(void) CERASTES_ENSURES(o, o == NULL || cerastes_owns_block(o))
{ struct entry *b = (struct entry *)vlibc_malloc(sizeof *b);
  if (b == NULL) abort();
  b->next = NULL; b->rec = NULL;
  return b;
}
void h(int k)
{ struct entry *c = (struct entry *)vlibc_malloc(sizeof *c);
  if (c == NULL) abort();
  c->next = NULL; c->rec = NULL;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (k > 0) { k = k - 1; }
  abort();
}
