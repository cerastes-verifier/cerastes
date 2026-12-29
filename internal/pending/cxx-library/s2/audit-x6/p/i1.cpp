#include <cerastes.h>
#include <arpa/inet.h>
int main()
    CERASTES_ENSURES(r, r == 1)
{
    return noexcept(htons(3)) ? 1 : 2;
}
