#ifndef OWN_TEXT_IF_H
#define OWN_TEXT_IF_H
#include <cerastes.h>

#if N == 3
int cap(void)
    CERASTES_ENSURES(r, r == 3);
#else
int cap(void)
    CERASTES_ENSURES(r, r == 4);
#endif
#endif
