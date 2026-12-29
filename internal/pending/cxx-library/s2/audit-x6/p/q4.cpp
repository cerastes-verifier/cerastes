#include <cerastes.h>
#include <arpa/inet.h>
namespace n { int htons(int x) CERASTES_REQUIRES(x < 100) CERASTES_ENSURES(r, r == x + 1); }
int main()
    CERASTES_ENSURES(r, r == 4)
{
    using n::htons;
    return htons(3);
}
