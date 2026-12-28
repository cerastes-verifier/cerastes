// expect: rejected cerastes-unsupported_annotation @ L16
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: a contract type, whose `fnptr_ext_<k>` is trusted
// Pre-registered from record 0078 item 10 (Part M), before any run: question 1547
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

typedef void setter(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id) && p->id == 5);  // <- here

void use(setter *f, struct item *p)
    CERASTES_REQUIRES(f != NULL && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  f(p);
}

int ident(int a)
{
  return a;
}
