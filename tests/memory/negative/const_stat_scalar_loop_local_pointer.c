// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_pointer_local.c
// Pins: a listed limit (fail closed), not a rule: a loop invariant that reads a read-only scalar through a pointer local is `permission`, as for a `const` array (the loop holds the block by its name, not through the pointer)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int main(void)
{
  const int *p = &K;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && *p == 5)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return *p - *p;
}
