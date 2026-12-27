#ifndef OWN_TEXT_REDECLARED_ENUMERATION_IN_HEADER_H
#define OWN_TEXT_REDECLARED_ENUMERATION_IN_HEADER_H
#include <cerastes.h>

enum e { A = 0, B = 1 };

void mode_take(unsigned v)
    CERASTES_REQUIRES(true);
#endif
