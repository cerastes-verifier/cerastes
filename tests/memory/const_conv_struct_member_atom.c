// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/reject_struct_const_pointee_contract.c`: a contract may own a member of a `const` structure pointee
#include <cerastes.h>

struct S {
  int x;
  int y;
};

void f(const struct S *p)
    CERASTES_REQUIRES(cerastes_owns(p->x))
    CERASTES_ENSURES(cerastes_owns(p->x) && p->x == 2);

int ident(int a)
{
  return a;
}
