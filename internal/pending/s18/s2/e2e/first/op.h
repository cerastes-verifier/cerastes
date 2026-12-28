#pragma once
#include <cerastes.h>
struct stack;
int same(const struct stack *a, const struct stack *b) CERASTES_ENSURES(r, r == (a == b));
