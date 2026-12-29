#include <cerastes.h>
#include <arpa/inet.h>
int main(void)
    CERASTES_ENSURES(r, r == 4)
{
    auto htons = [](int x) { return x + 1; };
    return htons(3);
}
