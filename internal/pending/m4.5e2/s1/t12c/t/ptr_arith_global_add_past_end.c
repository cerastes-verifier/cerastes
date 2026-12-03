// expect: error out-of-bounds @ L20
// expect: error out-of-bounds @ L25
// expect: frontend-warning pointer_outside_base_object @ L25
// expect: error out-of-bounds @ L30
// expect: frontend-warning pointer_outside_base_object @ L30
// expect: error out-of-bounds @ L41
// expect: frontend-warning pointer_outside_base_object @ L41
// expect: error out-of-bounds @ L47
// mode: c23, c++20
// twin: tests/memory/ptr_arith_global.c
// Pins: 0065 item 2 (Flips A: the program of the retired row of global_array_reject_expressions.c L37, with the bound loosened by one): g + i with i == 5 on four elements is more than one past the end: out-of-bounds; the same offset as a constant, g + 5 on four elements (question 474, question 480): `return g + 5;` is a plain addition, and an initializer (`int *q = g + 5;`) and a call argument (`take(g + 5)`) are the forms the front end folds to an address constant, each read from its original expression: out-of-bounds, and each also prints the front end's warning #170-D (pointer_outside_base_object, listed as a frontend-warning row: no compiler warns at any tier, measured in clang 21 and GCC 16, both modes, build/m4.5e2/t8/cells.tsv); and q + 5 for q = g, a pointer variable (no constant, no warning): out-of-bounds
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

static int g[4] = {1, 2, 3, 4};

int *plus(int i)
    CERASTES_REQUIRES(0 <= i && i <= 5)
{
  return g + i;  // <- here
}

int *constant_past_end(void)
{
  return g + 5;  // <- here
}

int *init_past_end(void)
{
  int *q = g + 5;  // <- here
  return q;
}

void take(int *)
{
  (void)0;
}

void call_past_end(void)
{
  take(g + 5);  // <- here
}

int *local_past_end(void)
{
  int *q = g;
  return q + 5;  // <- here
}
