#ifndef OWN_TEXT_PLAIN_CONTRACT_H
#define OWN_TEXT_PLAIN_CONTRACT_H
#include <cerastes.h>

int cap(void)
    CERASTES_ENSURES(r, r == 3);
#endif
