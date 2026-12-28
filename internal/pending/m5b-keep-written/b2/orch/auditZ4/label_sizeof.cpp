#include <cerastes.h>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
int main() CERASTES_ENSURES(r, r == 4)
{
    goto pair;
pair:
    return (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, std::integral_constant<bool, sizeof &&pair < 5>>{});
}
