// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_owns.c
// Pins: a callee keeps the ownership of the member: the holder cannot give it back at its closing brace
// Expected from record 0078 item 5 (S15), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

// Another unit defines it: it keeps the member it is given.
void keep(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1));

void lender(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1))
    CERASTES_ENSURES(cerastes_owns(p->m1))
{
  int v = A.m0;
  if (v != 1) {
    return;
  }
  keep(p);
}  // <- here

int main(void)
{
  return 0;
}
