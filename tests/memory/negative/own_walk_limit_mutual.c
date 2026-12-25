// expect: error leak @ L32
// expect: error leak @ L33
// mode: c23, c++20
// twin: tests/memory/own_walk_last.c
// Pins: 0077 'Not built' (M8): a walk over the nodes of a mutual cycle (the cursor assigned from a link of another node type) is no kept walk
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct B;

struct A {
  CERASTES_OWNING struct B *b;
  int k;
};

struct B {
  CERASTES_OWNING struct A *a;
  int m;
};

void a_walk(struct A *a)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
{
  CERASTES_INVARIANT(a == NULL || cerastes_owns_block(a))
  while (a != NULL) {
    struct B *b = a->b;
    if (b == NULL) {
      break;
    }
    a = b->a;
  }  // <- here
}
