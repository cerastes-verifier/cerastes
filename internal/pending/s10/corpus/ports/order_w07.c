// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/runs/order-w07.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 17: &tbl[*q][(free(q), 1)]: the read of *q and the free are not ordered in C.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int main(void)
{
  static const int tbl[4][4] = {{1, 2, 3, 4}};
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return 0;
  }
  *q = 0;
  const int *e = &tbl[*q][(free(q), 1)];
  return *e - 2;
}
