#ifndef OWN_TEXT_PATH_MAX_H
#define OWN_TEXT_PATH_MAX_H
#include <cerastes.h>
#include <limits.h>

#ifndef PATH_MAX
#define PATH_MAX 1024
#endif

int cap(void)
    CERASTES_ENSURES(r, r == PATH_MAX);
#endif
