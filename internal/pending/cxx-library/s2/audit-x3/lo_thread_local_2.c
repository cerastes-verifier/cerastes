#include <cerastes.h>
#include <threads.h>
int main(void)
    CERASTES_ENSURES(r, r == 2)
{
#ifdef thread_local
    return 2;
#else
    return 1;
#endif
}
