// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 1 (the parameter is a pointer to an integer) and item 6
// Pre-registered from record 0069 item 1 and 6, before any run; verifies in both modes: a read predicate over a pointer to an integer (a block of one int)
#include <cerastes.h>
#include <stdlib.h>

CERASTES_PREDICATE bool int_cell(int *p)
{
  return cerastes_owns_block(p);
}

int *create_int(void)
    CERASTES_ENSURES(r, int_cell(r))
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    abort();
  }
  *p = 3;
  CERASTES_FOLD(int_cell(p));
  return p;
}

void int_dispose(int *p)
    CERASTES_REQUIRES(int_cell(p))
{
  CERASTES_UNFOLD(int_cell(p));
  *p = 4;
  free(p);
}

int main(void)
{
  int *p = create_int();
  int_dispose(p);
  return 0;
}
