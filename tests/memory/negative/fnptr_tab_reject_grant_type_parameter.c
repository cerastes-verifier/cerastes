// expect: rejected cerastes-function_pointer_recursion @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_struct_nothing.c
// Pins: S4: a recursion through a contract type whose parameter reaches a table through a structure is refused: the pointer a parameter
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

static int handler(int x);

static void drive(visit_fn *v)
    CERASTES_REQUIRES(v != NULL)
{
  struct tab o = {{handler, NULL}};  // <- here
  v(&o);
}

static void nop(const struct tab *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s))
{
  (void)s;
}

static int handler(int x)
{
  drive(nop);
  return x;
}

int main(void)
{
  return handler(1);
}
