#include <cerastes.h>
#undef __INT_MAX__
#define __INT_MAX__ 5
#include <stdint.h>
#include <limits.h>
int main(void)
    CERASTES_ENSURES(r, r == 5)
{
    return INT_MAX + (int)(LONG_MAX > 5) + INT32_MAX%7;
}
