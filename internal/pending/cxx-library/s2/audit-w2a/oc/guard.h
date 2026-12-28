#pragma once
#include <cstdlib>
#include <cerastes.h>
int k(int x) CERASTES_REQUIRES(x == 0) CERASTES_ENSURES(r, r == 0);
