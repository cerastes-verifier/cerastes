#pragma once
#include <cerastes.h>
struct stack;
int same(const struct stack *a, const struct stack *b) CERASTES_REQUIRES(cerastes_live(a) && cerastes_live(b)) CERASTES_ENSURES(r, r == (a == b));
