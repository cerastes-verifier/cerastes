#ifndef OWN_TEXT_STRUCT_H
#define OWN_TEXT_STRUCT_H
#include <cerastes.h>

int cap(void)
    CERASTES_ENSURES(r, r == (int)sizeof(struct s));
#endif
