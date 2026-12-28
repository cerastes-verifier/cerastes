#ifndef OWN_TEXT_HAS_N_CONTRACT_H
#define OWN_TEXT_HAS_N_CONTRACT_H
#include <cerastes.h>

#if OWN_TEXT_HAS_N
int cap(void)
    CERASTES_ENSURES(r, r == 3);
#else
int cap(void)
    CERASTES_ENSURES(r, r == 4);
#endif
#endif
