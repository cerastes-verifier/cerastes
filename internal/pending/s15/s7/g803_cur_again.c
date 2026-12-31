#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct item { const int id; int count; };
struct rec { const int tag[2]; long n; };
struct box { struct item *it; int k; };
CERASTES_PURE bool is_pos(int k, const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= k && k < n) { return p[k] > 0; }
struct item *cur(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && r->id == 1);
struct rec *curr(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && r->tag[1] == 1);
const struct item *look(void) CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r) && r->id == 1);
struct item *make(void) CERASTES_ENSURES(r, cerastes_owns_block(r) && r->id == 1);
void f(void) 
{
  struct item *c = cur();
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c->id == 1 && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { c = cur(); c->count = 1; i++; }
  CERASTES_CHECK(c->id == 1);
}
