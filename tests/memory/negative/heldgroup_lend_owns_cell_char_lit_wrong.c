// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_cell_char_lit.c
// Pins: the function promises `*p == 'y'` after the callee stored 'x': one postcondition error at the closing brace
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: postcondition at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void set(char *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 'x')
{
  *p = 'x';
}

void f(char *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 'y')
{
  (void)"abc"[0];
  set(p);
}  // <- here

int main(void)
{
  return 0;
}
