#include <cerastes.h>
#define htons my_htons
#include <arpa/inet.h>
namespace n {
int my_htons(int c)
    CERASTES_REQUIRES(c < 100)
    CERASTES_ENSURES(r, r == c + 1)
{
    return c + 1;
}
int g()
    CERASTES_ENSURES(r, r == 4)
{
    return htons(3);
}
}
int main()
    CERASTES_ENSURES(r, r == 4)
{
    return n::g();
}
