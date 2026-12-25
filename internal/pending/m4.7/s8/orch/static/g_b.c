// caller: another file's bump changes ITS counter
#include "g.h"
int main(void)
{
  counter = 0;
  bump();
  CERASTES_CHECK(counter == 1);
  return 0;
}
