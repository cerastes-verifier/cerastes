// expect: error check @ L36
// mode: c23
// c-only: the program writes a `const` member through a cast into a block from `malloc`, which C allows; in C++ that member is a `const` object on the heap too
// twin: tests/memory/const_mem_forall_bodyless.c
// Pins: a block from `malloc` whose `const` member was written through a cast (C): the value and the clause stand behind the contract without a body, and `check(false)` fails
// Pre-registered at the join of S15's Part M with M4.5e3's session 4 from Audit J's programs and their run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct rec {
  const int id;
  int m[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }

void n(struct rec *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id) && cerastes_forall(pos_at, p->m, 4));

int hp(void)
{
  struct rec *p = (struct rec *)malloc(sizeof(struct rec));
  if (p == NULL) {
    return 0;
  }
  *(int *)&p->id = -5;
  p->m[0] = 1;
  p->m[1] = 1;
  p->m[2] = 1;
  p->m[3] = 1;
  n(p);
  CERASTES_CHECK(p->id == -5);
  CERASTES_CHECK(cerastes_forall(pos_at, p->m, 4));
  CERASTES_CHECK(false);  // <- a
  free(p);
  return 0;
}
