#include <cerastes.h>
#include <arpa/inet.h>
constexpr bool k = noexcept(htonl(3));
int main()
    CERASTES_ENSURES(r, r == 1)
{
    return k ? 1 : 2;
}
