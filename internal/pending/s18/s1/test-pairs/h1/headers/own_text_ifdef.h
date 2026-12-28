#ifndef OWN_TEXT_IFDEF_H
#define OWN_TEXT_IFDEF_H
#include <cerastes.h>

#ifdef N
int cap(void)
    CERASTES_ENSURES(r, r == 3);
#else
int cap(void)
    CERASTES_ENSURES(r, r == 4);
#endif
#endif
