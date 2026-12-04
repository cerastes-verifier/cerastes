// expect: error postcondition @ L21
// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/ptr_spec_struct_values.c
// Pins: 0065 item 7 over structures (audit round C-a, finding 6): the twin of the positive's `step`: the body returns `p`, the ensures says `r == p + i` and i may be nonzero: the postcondition fails at the return. WAITS ON THE ORCHESTRATOR with its positive (if the value form over structures is refused, this file is rejected at the ensures line, not an error twin)
// Corrected under question 160 after edg-backend report 8: `past` added (a result one past the last structure: Part X's `permission` row at its return, L27); the rows are L21 (postcondition, was L19) and L28 (permission) after the added row and comment lines.
// Pre-registered from audit round C-a (finding 6), before any run: postcondition at the return IF the form is built
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct P *step(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i)
{
  (void)n;
  (void)i;
  return p;  // <- here
}

struct P *past(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + n)
{
  return p + n;  // <- here
}
