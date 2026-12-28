#ifndef OWN_TEXT_OPEN_BRACE_H
#define OWN_TEXT_OPEN_BRACE_H
#include <cerastes.h>
static const int own_text_brace;
int cap(void)
    CERASTES_ENSURES(r, r == own_text_brace);
static const int own_text_brace = sizeof (char){ 0 }
#endif
