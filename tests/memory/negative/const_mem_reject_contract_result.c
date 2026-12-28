// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: the read goes through the result
// Pre-registered from record 0078 item 10 (Part M), before any run: question 1547
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it.
struct item *same(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == p && p->id == cerastes_old(p->id) && r->id == 5);  // <- here

int ident(int a)
{
  return a;
}
