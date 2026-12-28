#ifndef OWN_TEXT_LEVEL_BODY_H
#define OWN_TEXT_LEVEL_BODY_H
#include <cerastes.h>

#define OWN_TEXT_DEPTH __INCLUDE_LEVEL__

int cap(void)
    CERASTES_ENSURES(r, r == OWN_TEXT_DEPTH);
#endif
