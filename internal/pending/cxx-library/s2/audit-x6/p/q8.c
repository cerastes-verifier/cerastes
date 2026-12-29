#include <cerastes.h>
#include <ctype.h>
#include "q8.h"
int main(void)
    CERASTES_ENSURES(r, r == 4)
{
    return apply(3);
}
