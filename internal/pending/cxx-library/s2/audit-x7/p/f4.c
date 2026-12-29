#include <cerastes.h>
#include <stdlib.h>
#define CAT(a, b) CAT_(a, b)
#define CAT_(a, b) a##b
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int x = 1;
    (void)x;






















    int CAT(__f, __LINE__) = 1;
    return 1;
}
