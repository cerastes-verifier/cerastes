#include <cerastes.h>
#include <stdlib.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return _Generic(__f32(1.0), float: 1, default: 2);
}
