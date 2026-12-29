#include <cerastes.h>
#include <cstdlib>
#include <cassert>
#include <err.h>
#define DECL(n) int n = 0; n = n + 1; n = n - 1;
int f() CERASTES_ENSURES(r, r == 0) { DECL(exit) return exit; }
