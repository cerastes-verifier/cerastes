// expect: rejected cerastes-function_pointer_recursion @ L30
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_struct_nothing.c
// Pins: S4: a declared-only function whose atom reaches the table is refused: a whole member-array atom
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct tab
{
  int n;
  unop f[2];
};

void fire(const struct tab *s)
    CERASTES_REQUIRES(cerastes_reads(s->f))
    CERASTES_ENSURES(cerastes_reads(s->f));

static int handler(int x)
{
  struct tab o = {0, {NULL, NULL}};
  o.f[1] = handler;  // <- here
  fire(&o);
  return x;
}

int main(void)
{
  return handler(inc(0));
}
