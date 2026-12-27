#ifndef OWN_TEXT_QUIET_H
#define OWN_TEXT_QUIET_H
#include <cerastes.h>

int cap(void)
#ifndef QUIET
    CERASTES_ENSURES(r, r == 3)
#endif
    ;
#endif
