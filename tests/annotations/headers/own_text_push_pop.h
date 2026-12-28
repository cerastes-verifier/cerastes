#ifndef OWN_TEXT_PUSH_POP_H
#define OWN_TEXT_PUSH_POP_H
#include <cerastes.h>
#undef N
#define N 4
#pragma pop_macro("N")

int cap(void)
    CERASTES_ENSURES(r, r == N);
#endif
