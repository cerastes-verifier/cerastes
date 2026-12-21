// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668, Audit D2's pointer_cell: the cell is a `const char *` (a pointer cell) lent beside a literal; the callee sets it to null and the caller sees that
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

void clear(const char **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == NULL)
{
  *pp = NULL;
}

void f(const char **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == NULL)
{
  (void)"abc"[0];
  clear(pp);
}

int main(void)
{
  return 0;
}
