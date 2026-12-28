// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 11: where a pointer gives a `static const` block away to another file, the block itself stays known, pointer cells included; only what they point to is unknown
// Pre-registered from record 0078 item 11 ("`K` stays known"), before this file's first run
#include <cerastes.h>

struct H {
  int *m;
  int n;
};

static int g = 5;
static const H ch = {&g, 1};
static int *const tab[1] = {&g};
const H *gh = &ch;
extern const H *const ph = &ch;
int *const *gt = tab;

int main()
{
  CERASTES_CHECK(ch.n == 1 && ph->n == 1);
  CERASTES_CHECK(ch.m == &g && ph->m == &g && tab[0] == &g);
  return ch.n + ph->n - 2;
}
