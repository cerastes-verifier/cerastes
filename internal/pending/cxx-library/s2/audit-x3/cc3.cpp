#include <cerastes.h>
#if defined(__cpp_concepts) && __cpp_concepts >= 201907L
#define HC 1
#else
#define HC 0
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return HC;
}
