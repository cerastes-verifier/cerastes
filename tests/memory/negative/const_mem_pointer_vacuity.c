// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/const_mem_pointer.c
// Pins: `check(false)` at the end of `main`
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct link {
  int *const target;
  int n;
};

int main(void)
{
  int x = 5;
  int y = 1;
  struct link l = {&x, 0};
  *l.target = 6;
  l.n = *l.target;
  CERASTES_CHECK(l.target == &x && x == 6 && l.n == 6);
  if (l.target != &x || x != 6 || l.n != 6 || y != 1) {
    return 1;
  }
  CERASTES_CHECK(false);  // <- here
  return 0;  // end
}
