#ifndef OWN_TEXT_NORETURN_OWN_DEFINITION_H
#define OWN_TEXT_NORETURN_OWN_DEFINITION_H
#include <cerastes.h>

void widget_quit(int x)
    CERASTES_REQUIRES(x >= 0);
#endif
