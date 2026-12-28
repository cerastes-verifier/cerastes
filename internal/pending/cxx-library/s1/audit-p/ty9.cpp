#include <cstdlib>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1)
{
    long (*p)(long) noexcept = &std::labs;
    return p != nullptr ? 1 : 2;
}
int main() { return f(); }
