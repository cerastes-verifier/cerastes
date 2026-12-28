#include <string>
#include <cerastes.h>
struct S { int x; int y; };
int f()
    CERASTES_ENSURES(r, r == 24)
{
  const S u = {(int)sizeof(std::string), 2};
  S t = u;
  return t.x;
}
