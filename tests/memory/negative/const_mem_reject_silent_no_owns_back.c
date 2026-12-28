// expect: rejected cerastes-unsupported_annotation @ L16
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_says.c
// Pins: no `ensures` gives the object back: the owner of a heap block keeps the other half of the `const` member with its old value all the same
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it.
void take(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p));  // <- here

int ident(int a)
{
  return a;
}
