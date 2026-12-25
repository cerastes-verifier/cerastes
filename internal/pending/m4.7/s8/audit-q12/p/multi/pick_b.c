#include "pick.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  cb_t c = pick();
  int same = 0;
  if (c == inc) {
    same = 1;
  }
  CERASTES_CHECK(same == 1);
#ifdef AUD
  printf("c == inc: %d\n", same);
#endif
  return 0;
}
