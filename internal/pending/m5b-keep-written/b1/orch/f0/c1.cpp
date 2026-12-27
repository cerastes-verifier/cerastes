#include <string>
#include <cerastes.h>
int g = 1;
int h = 2;
static int* const p = (sizeof(std::string) == 24) ? &g : &h;
int* f()
    CERASTES_ENSURES(r, r == &g)
{
  return p;
}
