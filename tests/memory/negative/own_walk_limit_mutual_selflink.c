// expect: error leak @ L26
// mode: c23, c++20
// twin: tests/memory/own_walk_last.c
// Pins: 0077 'Not built' (M8): a node type on a cycle of the owning graph with another structure is no walked structure, also over its own self-link (item 1)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct B;

struct A {
  CERASTES_OWNING struct A *next;
  CERASTES_OWNING struct B *b;
};

struct B {
  CERASTES_OWNING struct A *a;
};

void a_walk(struct A *a)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
{
  CERASTES_INVARIANT(a == NULL || cerastes_owns_block(a))
  while (a != NULL) {
    a = a->next;
  }  // <- here
}
