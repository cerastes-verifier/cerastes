// expect: rejected cerastes-unsupported_annotation @ L10
// mode: c23, c++20
// twin: tests/memory/ptr_spec_elem_atom_get_set.c
// Pins: 0065 items 8 and 9 (OPEN, edg-backend report 5 Q5): `owns(p[0])` as the requires atom and `owns_range(p, 1)` as the ensures atom: the element atom's count is a `long` constant 1, a written `1` is an `int` and `same_pure_expr` compares by type, so the encoder refuses the pair as "another count or offset"
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 section 6 Q5; the default build is a refusal) UNSURE: DEPENDS ON Q5: if the orchestrator says the pair must match, change this file to a `verified` positive (keep the body) and move it to tests/memory/
#include <cerastes.h>

int f(int *p, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns(p[0]))
    CERASTES_ENSURES(cerastes_owns_range(p, 1))  // <- here
{
  (void)p;
  return 0;
}
