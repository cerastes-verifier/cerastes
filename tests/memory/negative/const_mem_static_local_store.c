// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_mem_global.c
// Pins: a store into the `const` member of a `static` local
// Pre-registered from record 0078 item 10 (Part M), before any run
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
  *(int *)&s.id = s.id;  // <- here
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
