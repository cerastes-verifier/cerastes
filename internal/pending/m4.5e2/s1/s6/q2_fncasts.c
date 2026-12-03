#include <cerastes.h>

typedef void fn(void);

void fadd(int *p)
{
  (void)((fn *)p + 1);
}
