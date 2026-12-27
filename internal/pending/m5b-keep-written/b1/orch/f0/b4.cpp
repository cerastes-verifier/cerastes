#include <string>
#include <cerastes.h>
struct S { int x; int y; };
const S u = {(int)sizeof(std::string), 2};
int g()
    CERASTES_ENSURES(r, r == 24)
{
  S t = u;
  return t.x;
}
