#include "k.h"
#include <stdlib.h>
void f(void)
{
  keep_slot(&K[1]);
  abort();
}
