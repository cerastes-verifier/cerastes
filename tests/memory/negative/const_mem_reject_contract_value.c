// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: a bodiless `ensures` says that a `const` member changed under `owns(*p)`
// Pre-registered from record 0078 item 10 (Part M), before any run: question 1547
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it.
void set(struct item *p, int v)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id) && p->id == v);  // <- here

int ident(int a)
{
  return a;
}
