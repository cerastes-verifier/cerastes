#ifndef OWN_TEXT_COLOR_CONTRACT_H
#define OWN_TEXT_COLOR_CONTRACT_H
#include <cerastes.h>

#define X(a) a,
enum color {
#include "own_text_colors.def"
};
#undef X

int first_color(void)
    CERASTES_ENSURES(r, r == (int)OWN_TEXT_RED);
#endif
