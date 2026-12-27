#include <string>
#include <cerastes.h>
struct S { int x; int y; };
int g()
    CERASTES_ENSURES(r, r == 24)
{
  return S{(int)sizeof(std::string), 2}.x;
}
