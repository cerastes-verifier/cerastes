#ifndef OWN_TEXT_ERASE_H
#define OWN_TEXT_ERASE_H
#include <cerastes.h>

#ifndef OWN_TEXT_CONTRACT
#define OWN_TEXT_CONTRACT(c) c
#endif

int cap(void)
    OWN_TEXT_CONTRACT(CERASTES_ENSURES(r, r == 3));
#endif
