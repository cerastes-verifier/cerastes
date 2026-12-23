// expect: error uninitialized @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_marker_ref.c
// Pins: S3: an initialization marker on a table of function pointers, as on a table of enumerations: the same through a structure member that is a table, one element written
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int zero(int x)
{
  (void)x;
  return 0;
}

struct ops
{
  unop tab[2];
};

static void fill(CERASTES_REF_TO_UNINIT struct ops *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o))
{
  o->tab[0] = zero;
}

int main(void)
{
  struct ops o;
  fill(&o);
  return o.tab[1] != NULL;  // <- here
}
