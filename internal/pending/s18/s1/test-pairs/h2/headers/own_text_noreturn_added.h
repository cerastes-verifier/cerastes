#ifndef OWN_TEXT_NORETURN_ADDED_H
#define OWN_TEXT_NORETURN_ADDED_H
#include <cerastes.h>

void widget_stop(int x)
    CERASTES_REQUIRES(x >= 0);
#endif
