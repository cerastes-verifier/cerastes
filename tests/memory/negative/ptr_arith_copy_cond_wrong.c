// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/memory/ptr_arith_copy_cond.c
// Pins: 0065 item 2 (audit round B2, k01): the twin of ptr_arith_copy_cond.c: the copied element is a[1] == 2 on both arms, the postcondition claims 5: postcondition at the return. NOT pinned: the comma source (k02, *(c, p - 1)): it verifies and its Viper is refused by the lint (listed for S9: no test may hold it)
// Pre-registered from the auditor's probe k01b_cond_bad.c (both modes, build/m4.5e2/audit-B2/copy), before any run on the recomposed joined build
#include <cerastes.h>
#include <stddef.h>
struct Q { int a[2]; int k; };
struct O { struct Q in; int z; };
int f(int c)
    CERASTES_ENSURES(r, r == 5)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  struct Q t = *(c ? p - 1 : &v[0]);
  return t.a[1];
}
