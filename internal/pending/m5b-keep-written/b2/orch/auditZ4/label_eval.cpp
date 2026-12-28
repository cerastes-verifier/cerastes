#include <cerastes.h>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
int g(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long) CERASTES_ENSURES(r, r == 2) { return 2; }
int main() CERASTES_ENSURES(r, r == 1)
{
  goto pair;
pair:
  return g((std::conditional_t<sizeof &&pair < 5 || (sizeof(std::string) == 24), int, long>{}));
}
