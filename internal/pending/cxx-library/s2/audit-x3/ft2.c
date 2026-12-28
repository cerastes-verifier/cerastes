#include <cerastes.h>
#include <stdlib.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return _Generic((_Float32)0, float: 1, default: 2);
}
