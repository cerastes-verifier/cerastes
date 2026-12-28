#include <cerastes.h>
#define HAS_CONCEPTS (__cpp_concepts >= 201907L)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if HAS_CONCEPTS
    return 1;
#else
    return 2;
#endif
}
