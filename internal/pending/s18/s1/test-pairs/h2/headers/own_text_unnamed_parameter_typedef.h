#ifndef OWN_TEXT_UNNAMED_PARAMETER_TYPEDEF_H
#define OWN_TEXT_UNNAMED_PARAMETER_TYPEDEF_H
#include <cerastes.h>

int any_id(int x)
    CERASTES_ENSURES(r, r == x);
#endif
