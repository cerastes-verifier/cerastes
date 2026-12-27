#ifndef OWN_TEXT_LEVEL_H
#define OWN_TEXT_LEVEL_H
#include <cerastes.h>

int cap(void)
    CERASTES_ENSURES(r, r == __INCLUDE_LEVEL__);
#endif
