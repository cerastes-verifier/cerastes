#ifndef OWN_TEXT_PATH_BOUND_H
#define OWN_TEXT_PATH_BOUND_H
#include <cerastes.h>
#include <limits.h>

int cap(void)
    CERASTES_ENSURES(r, r == PATH_MAX);
#endif
