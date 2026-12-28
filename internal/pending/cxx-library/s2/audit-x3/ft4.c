#include <cerastes.h>
#include <stdlib.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return _Generic(__f64(1.0), double: 1, default: 2);
}
