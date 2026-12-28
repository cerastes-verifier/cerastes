// expect: rejected cerastes-unsupported_annotation @ L15
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_says.c
// Pins: a contract type that says nothing about `id`
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

typedef void setter(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))  // <- here
    CERASTES_ENSURES(cerastes_owns(*p));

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
