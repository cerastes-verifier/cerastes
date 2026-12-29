#include <cerastes.h>
#include <cstddef>
#include <cstdlib>
#if __CONCAT(__cpp_const, expr) >= 202002L
#define V 2
#else
#define V 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return V;
}
