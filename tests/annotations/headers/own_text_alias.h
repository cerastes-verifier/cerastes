#ifndef OWN_TEXT_ALIAS_H
#define OWN_TEXT_ALIAS_H
#include <cerastes.h>
#define OWN_TEXT_ENSURES CERASTES_ENSURES

int cap(void)
    CERASTES_ENSURES(r, r == 3);
#endif
