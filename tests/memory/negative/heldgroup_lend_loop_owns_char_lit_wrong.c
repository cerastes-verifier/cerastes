// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_loop_owns_char_lit.c
// Pins: a check in the loop that `*p` is 'y' after the callee wrote 'x': one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>


void set(char *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 'x')
{
  *p = 'x';
}

void f(char *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)"abc"[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    set(p);
    CERASTES_CHECK(*p == 'y');  // <- here
    i++;
  }
}

int main(void)
{
  return 0;
}
