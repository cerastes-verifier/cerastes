// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: an array of pointers as a member of a `static const` structure: the values are known, the pointee needs its own permission
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct hub {
  int *p[3];
  int n;
};

static int x = 3;
static int y = 4;
static const struct hub H = {{&x, &y}, 2};

int main(void)
{
  int *p0 = H.p[0];
  int *p1 = H.p[1];
  int *p2 = H.p[2];
  CERASTES_CHECK(p0 == &x && p1 == &y && p2 == NULL && H.n == 2);
  int i = 1;
  *H.p[i] = 40;
  CERASTES_CHECK(y == 40 && *H.p[0] == 3);
  return y - 40 + (p0 != &x) + (p1 != &y) + (p2 != NULL);
}
