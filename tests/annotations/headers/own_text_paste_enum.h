#ifndef OWN_TEXT_PASTE_ENUM_H
#define OWN_TEXT_PASTE_ENUM_H
#include <cerastes.h>
#define OWN_TEXT_CAT2(a, b) a##b

enum { OWN_TEXT_PASTED = OWN_TEXT_CAT2(LIM, IT) };

int cap(void)
    CERASTES_ENSURES(r, r == OWN_TEXT_PASTED);
#endif
