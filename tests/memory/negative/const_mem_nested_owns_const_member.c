// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/const_mem_nested.c
// Pins: `owns(t->origin)`: the place is under a `const` member, so the atom asks `write`
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct pos {
  const int line;
  int col;
};

struct tok {
  struct pos at;
  const struct pos origin;
  int kind;
};

static void touch(struct tok *t)
    CERASTES_REQUIRES(cerastes_owns(t->origin))
    CERASTES_ENSURES(cerastes_owns(t->origin))
{
  (void)t;
}

int main(void)
{
  struct tok t = {{1, 2}, {3, 4}, 5};
  touch(&t);  // <- here
  return 0;
}
