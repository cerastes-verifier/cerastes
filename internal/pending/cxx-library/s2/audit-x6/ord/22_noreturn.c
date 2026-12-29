#include <cerastes.h>
#include <stdlib.h>
#include <stdnoreturn.h>
#if __STDC_VERSION__ >= 201112L
noreturn void die(void);
#endif
#ifndef thread_local
#define thread_local _Thread_local
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
