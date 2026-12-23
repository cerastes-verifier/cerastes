// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_struct_nothing.c
// Pins: R8: `cerastes_live` still binds: a null argument
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

struct tab
{
  unop_fn *f[2];
};

void fire(const struct tab *s)
    CERASTES_REQUIRES(cerastes_live(s))
    CERASTES_ENSURES(cerastes_live(s));

static int handler(int x)
{
  struct tab o = {{NULL, NULL}};
  fire(&o);
  fire(NULL);  // <- here
  return x;
}

int use(void)
{
  unop_fn *h[1] = {handler};
  return h[0] != NULL;
}
