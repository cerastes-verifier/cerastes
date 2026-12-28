// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_says.c
// Pins: the `const` leaf of a member structure
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct outer {
  struct item in;
  int m;
};

// Another unit defines it.
void touch(struct outer *p)
    CERASTES_REQUIRES(cerastes_owns(*p))  // <- here
    CERASTES_ENSURES(cerastes_owns(*p) && p->m == 0);

int ident(int a)
{
  return a;
}
