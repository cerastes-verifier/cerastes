#include <cerastes.h>
#define X_202002L 1
#define X_202002 2
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if CAT(X_, __cpp_concepts) == 1
    return 1;
#else
    return 2;
#endif
}
