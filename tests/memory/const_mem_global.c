// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a structure global and a `static` local with a `const` member: the global's value is read in `main`, the other member written
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static struct item g = {1, 2};

static int next(void)
{
  static struct item s = {3, 0};
  if (s.count < 100 && s.id != 0) {
    s.count++;
  }
  return s.count;
}

int main(void)
{
  CERASTES_CHECK(g.id == 1 && g.count == 2);
  g.count = 5;
  CERASTES_CHECK(g.id == 1 && g.count == 5);
  int first = next();
  int second = next();
  if (g.id != 1 || g.count != 5 || first != 1 || second != 2) {
    return 1;
  }
  return 0;  // end
}
