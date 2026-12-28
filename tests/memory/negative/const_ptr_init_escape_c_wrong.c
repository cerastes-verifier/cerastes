// expect: error check @ L23
// mode: c23
// c-only: C has no initializer that runs before `main`
// twin: tests/memory/const_ptr_init_escape_c.c
// Pins: record 0041 item 3: the value `g` keeps in C is its initializer's
// Pre-registered from record 0078 item 11 and audit P (C is not affected), before this file's first run
#include <cerastes.h>

struct H {
  int *m;
  int n;
};

static int g = 5;
static const struct H ch = {&g, 1};
static int *const tab[1] = {&g};
const struct H *gh = &ch;
const struct H *const ph = &ch;
int *const *gt = tab;

int main(void)
{
  CERASTES_CHECK(g == 6);  // <- here
  return g - 5;
}
