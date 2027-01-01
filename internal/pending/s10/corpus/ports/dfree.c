// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/dfree.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 21: a freed pointer stored back through char ** and freed again.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int main(void)
{
  char *data = NULL;
  char **p = &data;
  {
    char *d = (char *)malloc(100);
    if (d == NULL) {
      exit(1);
    }
    free(d);
    *p = d;
  }
  free(data);
  return 0;
}
