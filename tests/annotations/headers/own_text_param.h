#ifndef OWN_TEXT_PARAM_H
#define OWN_TEXT_PARAM_H
#include <cerastes.h>

int twice(int N)
    CERASTES_REQUIRES(0 <= N && N < 100)
    CERASTES_ENSURES(r, r == 2 * N);
#endif
