// audit C-a item 3: a code ordering as an index (C only: C++ reads the bool index as char_subscripts)
#include <cerastes.h>
int f_index(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(!(p < q));
  return a[p < q];  // L6 expect pointer-comparison
}
