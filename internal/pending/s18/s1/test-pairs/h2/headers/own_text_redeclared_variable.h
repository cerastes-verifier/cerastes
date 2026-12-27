#ifndef OWN_TEXT_REDECLARED_VARIABLE_H
#define OWN_TEXT_REDECLARED_VARIABLE_H
#include <cerastes.h>

extern unsigned own_text_mode;

void mode_check(void)
    CERASTES_REQUIRES(cerastes_owns(own_text_mode))
    CERASTES_ENSURES(cerastes_owns(own_text_mode));
#endif
