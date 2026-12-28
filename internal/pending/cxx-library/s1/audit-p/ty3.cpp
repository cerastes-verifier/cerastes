#include <cstdlib>
#include <cerastes.h>
char pick(void (*)(void*) noexcept);
long pick(void (*)(void*));
int f() CERASTES_ENSURES(r, r == 8)
{
    return sizeof(pick(&std::free));
}
int main() { return f(); }
