#include <cerastes.h>
#define HC (__cpp_concepts)
#if HC
#endif
int main()
    CERASTES_ENSURES(r, r == 1)
{
    return sizeof(HC) == 8 ? 1 : 2;
}
