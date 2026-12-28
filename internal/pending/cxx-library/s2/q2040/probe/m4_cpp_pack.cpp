#include <cerastes.h>

int main()
    CERASTES_ENSURES(r, r == 2)
{
#ifdef __cpp_pack_indexing
    return 1;
#else
    return 2;
#endif
}
