#include <cerastes.h>
template <class T> concept C = true;
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if __cpp_concepts + 0 == 202002 \
 && 1
    return 1;
#else
    return 2;
#endif
}
