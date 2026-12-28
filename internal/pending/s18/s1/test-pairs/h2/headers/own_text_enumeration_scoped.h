#ifndef OWN_TEXT_ENUMERATION_SCOPED_H
#define OWN_TEXT_ENUMERATION_SCOPED_H
#include <cerastes.h>

enum class mode;

void mode_take(mode v)
    CERASTES_REQUIRES(true);

void mode_keep(mode *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));
#endif
