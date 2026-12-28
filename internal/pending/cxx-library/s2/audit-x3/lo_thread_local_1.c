#include <cerastes.h>
#include <threads.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef thread_local
    return 2;
#else
    return 1;
#endif
}
