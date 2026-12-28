// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_says.c
// Pins: one of two `const` leaves restated
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct two {
  const int a;
  const int b;
};

// Another unit defines it.
void touch(struct two *p)
    CERASTES_REQUIRES(cerastes_owns(*p))  // <- here
    CERASTES_ENSURES(cerastes_owns(*p) && p->a == cerastes_old(p->a));

int ident(int a)
{
  return a;
}
