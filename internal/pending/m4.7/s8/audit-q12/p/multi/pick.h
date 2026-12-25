#ifndef PICK_H
#define PICK_H
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*cb_t)(int);
static inline int inc(int x) { return x < INT_MAX ? x + 1 : x; }
cb_t pick(void)
    CERASTES_ENSURES(r, r == inc);
#endif
