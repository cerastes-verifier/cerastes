#include <cerastes.h>
#include <type_traits>
int hh(char* p);
char hh(bool p);
int main() CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::conditional_t<(sizeof(hh("ab")) == 4), int, long>{});
}
