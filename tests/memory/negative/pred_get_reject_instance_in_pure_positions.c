// expect: rejected cerastes-call_in_annotation @ L27
// expect: rejected cerastes-call_in_annotation @ L35
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 1 (the precedence: a predicate named where no instance may stand keeps `call_in_annotation` at the call): an instance in a getter's `ensures` and in a `pure` function's body
// Pre-registered from record 0069 item 1 and edg-backend report 4, before any run; two refusals at the instance (the encoder's unchanged tag); the second function is a `pure` function whose `requires` holds NO instance (one that holds an instance is a getter, and its body shape is refused first: edg-backend report 5) and that carries a contract (a `pure` function with none is not read, so its body is never judged: first run)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_value(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

CERASTES_PURE int bad_ensures(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c) && r == 0)  // <- here
{
  return cerastes_unfolding(cell(c), c->x);
}

CERASTES_PURE bool bad_body(int n)
    CERASTES_REQUIRES(0 <= n)
{
  return cell(NULL);  // <- here2
}
