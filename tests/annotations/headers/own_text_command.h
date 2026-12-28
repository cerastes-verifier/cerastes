#ifndef OWN_TEXT_COMMAND_H
#define OWN_TEXT_COMMAND_H
#include <cerastes.h>

#if H
int cap(void)
    CERASTES_ENSURES(r, r == 3);
#else
int cap(void)
    CERASTES_ENSURES(r, r == 4);
#endif
#endif
