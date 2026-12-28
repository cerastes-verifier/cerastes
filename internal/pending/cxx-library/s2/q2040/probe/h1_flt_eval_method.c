#include <cerastes.h>
#include <float.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef __FLT_EVAL_METHOD__
    return 1;
#else
    return 2;
#endif
}
