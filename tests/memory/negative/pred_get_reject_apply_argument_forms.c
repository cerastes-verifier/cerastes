// expect: rejected cerastes-unsupported_annotation @ L27
// expect: rejected cerastes-unsupported_annotation @ L34
// expect: rejected cerastes-unsupported_annotation @ L41
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 and the Not built list (home M8, a new home beyond the plan's section 1): a getter's instance parameter given an argument that is neither a parameter nor, in an `ensures`, the result: a constant, a load `*pp`, an offset `c + 1`
// Pre-registered from record 0069 item 8 and edg-backend report 4, before any run; three refusals at the argument (the encoder's tag; UNSURE of the offset form: a pointer sum in a contract may be refused earlier by its own rule)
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

int arg_null(void)
    CERASTES_ENSURES(r, r == cell_value(NULL))  // <- here
{
  return 0;
}

int arg_load(struct cell **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(r, r == cell_value(*pp))  // <- here2
{
  return 0;
}

int arg_offset(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c) && r == cell_value(c + 1))  // <- here3
{
  return 0;
}
