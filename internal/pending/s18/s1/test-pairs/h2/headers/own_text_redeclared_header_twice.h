#ifndef OWN_TEXT_REDECLARED_HEADER_TWICE_H
#define OWN_TEXT_REDECLARED_HEADER_TWICE_H
#include <cerastes.h>

enum e { A = 0, B = 1 };

enum e mode_get(void)
    CERASTES_REQUIRES(true);

unsigned mode_get(void);
#endif
