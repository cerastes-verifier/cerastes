// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_body.c
// Pins: a loop clause `owns(*c)` over a local with a `const` member asks `write` at the entry
// Pre-registered from record 0078 item 10 (Part M), before any run: a listed limit; the failing line (clause or `while`) is the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->count = i;
    i++;
  }
  return 0;
}
