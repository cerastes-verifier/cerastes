#include <string>
#include <cerastes.h>
int g = 1;
int h = 2;
struct S { int* p; int n; };
static const S K = {(sizeof(std::string) == 24) ? &g : &h, 1};
int* f()
    CERASTES_ENSURES(r, r == &g)
{
  return K.p;
}
