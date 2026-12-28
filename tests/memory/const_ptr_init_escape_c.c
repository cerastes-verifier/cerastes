// expect: verified
// expect: native-ok
// mode: c23
// c-only: C has no initializer that runs before `main`
// Pins: record 0041 item 3: in C the same pointer globals give nothing away: `g` keeps its initial value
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
  CERASTES_CHECK(g == 5);
  return g - 5;
}
