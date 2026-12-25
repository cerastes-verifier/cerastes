// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: an allocation cast to a pointer to `const` has the typed view of the pointee without `const`; the block is written through a cast back and freed
// Pre-registered from record 0078 item 3 (Part C), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int use(void)
    CERASTES_ENSURES(r, r == 3 || r == -1)
{
  const int *p = (const int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *(int *)p = 3;
  int v = *p;
  free((void *)p);
  return v;
}
