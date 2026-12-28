#include <string>
#include <cerastes.h>
struct S { int x; int y; };
int get(S s)
    CERASTES_ENSURES(r, r == s.x)
{
  return s.x;
}
int g()
    CERASTES_ENSURES(r, r == 24)
{
  return get(S{(int)sizeof(std::string), 2});
}
