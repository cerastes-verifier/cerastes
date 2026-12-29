#include <cerastes.h>
#include <arpa/inet.h>
int fn(int) noexcept(noexcept(htons(3)));
inline int g(int x) noexcept(noexcept(htons(3))) { return x; }
int main()
    CERASTES_ENSURES(r, r == 1)
{
    return noexcept(g(1)) ? 1 : 2;
}
