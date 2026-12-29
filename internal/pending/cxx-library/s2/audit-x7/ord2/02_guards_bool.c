#include <cerastes.h>
#include <stdbool.h>
#ifndef __bool_true_false_are_defined
typedef int bool;
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    bool b = true;
    return b;
}
