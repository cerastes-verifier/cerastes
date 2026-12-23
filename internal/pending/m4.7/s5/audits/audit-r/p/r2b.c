#include <cerastes.h>
#include <stddef.h>
#include "r2.h"
unop pick(int k) CERASTES_ENSURES(r, true)
{
  (void)k;
  return NULL;
}
int main(void) { return pick(1)(2); }
