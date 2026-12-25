#include <cerastes.h>
#include <stdio.h>
static int calls;
#ifdef __cplusplus
constexpr
#endif
static int touch(void) { ++calls; return 1; }
int main(void)
{
  int i = 0, z = 0;
  (void)z;
  CERASTES_KEEPS(touch() > 0 && i++ >= 0 && 1 / z, cerastes_whole(touch()) == 1)
  CERASTES_INVARIANT(i >= 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { ++i; }
  CERASTES_KEEPS()
  CERASTES_DECREASES(6 - i)
  for (; i < 6; ++i) { }
  printf("%d %d\n", calls, i);
  return 0;
}
