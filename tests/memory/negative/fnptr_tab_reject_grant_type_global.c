// expect: rejected cerastes-function_pointer_recursion @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_struct_nothing.c
// Pins: S4: a recursion through a contract type whose parameter reaches a table through a structure is refused: the pointer in a global
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

struct tab
{
  unop f[2];
};

typedef void visit_fn(const struct tab *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s));

visit_fn *gv;

static int handler(int x)
    CERASTES_REQUIRES(cerastes_reads(gv))
    CERASTES_ENSURES(cerastes_reads(gv))
{
  struct tab o = {{NULL, NULL}};
  o.f[0] = handler;  // <- here
  if (gv != NULL)
  {
    gv(&o);
  }
  return x;
}

int main(void)
{
  return 0;
}
