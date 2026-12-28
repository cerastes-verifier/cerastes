// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_lend_member.c
// Pins: a callee under `owns(p->id)`, a member atom over the `const` member, asks `write`: the caller holds the const share, so the call fails
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void poke(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(p->id))
    CERASTES_ENSURES(cerastes_owns(p->id))
{
  *(int *)&p->id = 9;
}

int main(void)
{
  struct item a = {1, 2};
  poke(&a);  // <- here
  return 0;
}
