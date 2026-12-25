#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  st.x = 0;
  bump();
  CERASTES_CHECK(st.x == 1);
#ifdef AUD
  printf("%d\n", (st.x == 1) ? 1 : 0);
#endif
  return 0;
}
