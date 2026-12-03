#include <cerastes.h>
int g;
int *f()
{
  return &g + 2;
}
