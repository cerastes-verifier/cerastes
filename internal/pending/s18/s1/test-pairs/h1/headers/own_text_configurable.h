#ifndef OWN_TEXT_CONFIGURABLE_H
#define OWN_TEXT_CONFIGURABLE_H
#include <cerastes.h>

#ifndef OWN_TEXT_CONFIG_CAP
#define OWN_TEXT_CONFIG_CAP 8
#endif

int cap(void)
    CERASTES_ENSURES(r, r == OWN_TEXT_CONFIG_CAP);
#endif
