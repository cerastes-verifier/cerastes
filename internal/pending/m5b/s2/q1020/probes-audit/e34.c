#include <cerastes.h>
int g(int a) CERASTES_REQUIRES(a > 0
#pragma once
) CERASTES_ENSURES(r, r == a) { return a; }
