#include <cerastes.h>
#include <arpa/inet.h>
int main()
    CERASTES_ENSURES(r, r == 3)
{
    typedef long htons;
    return static_cast<int>(htons(3));
}
