// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L41
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_struct_array_init.c
// Pins: S2: a cell deep in an automatic array of structures keeps its own function type: a variable of another type, an element of a `const` table of another type, a pointer to a cell of another type
// From Audit R's probes (M4.7 session 5, S2 to S4; re-read R2, S3)
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);
typedef int pos_fn(int x)
    CERASTES_ENSURES(r, r > 0);

static int inc(int x)
{
  return x < 100 ? x + 1 : x;
}

static unop const ct[2] = {inc, NULL};

struct pt { pos_fn *t[2]; };

int variable(unop u)
{
  struct pt a[2] = {{{u, NULL}}};  // <- here
  return a[0].t[0] != NULL;
}

struct qt { unop *q[2]; };

int element(void)
{
  struct pt a[2] = {{{ct[0], NULL}}};  // <- also
  return a[0].t[0] != NULL;
}

int cell_pointer(pos_fn **g)
{
  // a pointer to a cell of another type
  struct qt a[2] = {{{g, NULL}}};  // <- third
  return a[0].q[0] != NULL;
}
