#ifndef OWN_TEXT_LIMIT_CONTRACT_H
#define OWN_TEXT_LIMIT_CONTRACT_H
#include <cerastes.h>

int cap(void)
    CERASTES_ENSURES(r, r == LIMIT);
#endif
