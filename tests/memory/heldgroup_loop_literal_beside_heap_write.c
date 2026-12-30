// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 5: one loop reads a pointer into a literal and writes a `malloc`ed cell through a second pointer: the cell keeps its whole share, and the literal is read after the loop (before: an internal error)
// Expected from record 0087 item 5 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int main(void)
{
  const char *c = "abc";
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 0;
  int *r = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && r == p && cerastes_owns(*p) && *p == i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (*c == 'a') {
      *r += 1;
    }
    i += 1;
  }
  CERASTES_CHECK(*p == 3 && c[0] == 'a');
  free(p);
  return 0;
}
