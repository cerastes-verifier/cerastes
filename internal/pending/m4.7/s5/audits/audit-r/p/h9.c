#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
unop *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static unop tab[2];
  return &tab[0];
}
int main(void) { return where() != NULL; }
