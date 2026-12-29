#include <cerastes.h>
#include <arpa/inet.h>
static_assert(noexcept(htons(3)));
int main()
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
