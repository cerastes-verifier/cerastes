#include <cerastes.h>

int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    long a[1] = {1}; (void)a;
#ifdef __cpp_concepts
    return 1;
#endif
    return (int)(__cpp_concepts - 202001);
}
