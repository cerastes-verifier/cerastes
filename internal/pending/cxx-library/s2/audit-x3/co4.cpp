#include <cerastes.h>
#include <arpa/inet.h>
struct F {
    int operator()(int x) const
        CERASTES_REQUIRES(x < 100)
        CERASTES_ENSURES(r, r == x + 1)
    { return x + 1; }
};
int main()
    CERASTES_ENSURES(r, r == 4)
{
    F htons{};
    return htons(3);
}
