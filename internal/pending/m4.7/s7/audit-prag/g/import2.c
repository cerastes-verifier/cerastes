#include <cerastes.h>
#include "d1/i.h"
#import "d1/i.h"
int main(void)
{
#ifdef SECOND
  int v = 1;
#else
  int v = 2;
#endif
  CERASTES_CHECK(v == 2);
  return v == 2 ? 0 : 1;
}
