#include <cerastes.h>
#include <float.h>
#define ID(x) x
int main(void)
    CERASTES_ENSURES(r, r == 2)
{
#if FLT_ROUNDS == 1
    return 1;
#else
    return 2;
#endif
}
