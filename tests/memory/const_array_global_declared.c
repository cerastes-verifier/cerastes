// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a const int table[3] = {1, 2, 3}; as a global (the declaration that global_array_reject_qualifiers.c pinned as refused at L11 until C2; its volatile and _Atomic rows L12 and L13 stay): accepted, read once so that no compiler warns of an unused const
// Pre-registered from record 0075 item 11 (b) (the lifted L11 row of global_array_reject_qualifiers.c) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
const int table[3] = {1, 2, 3};

int first(void)
    CERASTES_ENSURES(r, r == 1)
{
  return table[0];
}

int ident(int a)
{
  return a;
}
