#include <cerastes.h>
#include <stddef.h>
struct N { struct N *next; struct N *prev; struct N *other; int v; };
// wrong: v[0].next->next->next is v[0], whose v is 1
int ring(void) CERASTES_ENSURES(r, r == 5)
{
  struct N v[3] = {{0, 0, 0, 1}, {0, 0, 0, 2}, {0, 0, 0, 3}};
  v[0].next = &v[1]; v[1].next = &v[2]; v[2].next = &v[0];
  v[0].prev = &v[2]; v[1].prev = &v[0]; v[2].prev = &v[1];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i < 3 + 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].other = &v[i]; i = i + 1; }
  return v[0].next->next->next->v;
}
// wrong: q->prev may be anything; the range's pointers point where nobody says
void range_ptr(struct N *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0].next == p[1].prev)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].other = p[i].next; i = i + 1; }
}
