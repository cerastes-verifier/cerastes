#include <cerastes.h>

int (*step(int (*q)[3]))[3]
{
  return q + 1;
}
