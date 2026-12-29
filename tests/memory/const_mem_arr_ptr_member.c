// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an element with a `T *const` member: written through `*`, the pointer read back in a local and in `main`'s global
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct slot {
  int *const cell;
  int n;
};

static int x = 1;
static int y = 2;
static struct slot gs[2] = {{&x, 0}, {&y, 0}};

int main(void)
{
  int u = 3;
  int v = 4;
  struct slot a[2] = {{&u, 0}, {&v, 0}};
  *a[1].cell = 5;
  *gs[0].cell = 6;
  CERASTES_CHECK(v == 5 && x == 6 && a[0].cell == &u && gs[1].cell == &y);
  return (v == 5 && x == 6) ? 0 : 1;
}
