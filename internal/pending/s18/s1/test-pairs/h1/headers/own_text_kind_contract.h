#ifndef OWN_TEXT_KIND_CONTRACT_H
#define OWN_TEXT_KIND_CONTRACT_H
#include <cerastes.h>

int cap(void)
    CERASTES_ENSURES(r, r == (int)cfg::lim_);
#endif
