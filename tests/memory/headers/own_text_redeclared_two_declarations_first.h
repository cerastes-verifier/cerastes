#ifndef OWN_TEXT_REDECLARED_TWO_DECLARATIONS_FIRST_H
#define OWN_TEXT_REDECLARED_TWO_DECLARATIONS_FIRST_H
#include <cerastes.h>

enum e { A = 0, B = 1 };

void mode_take(unsigned v)
    CERASTES_REQUIRES(true);

void mode_take(enum e v);
#endif
