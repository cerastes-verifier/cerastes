#include <cerastes.h>
#include <cassert>
#include <cctype>
#include <cmath>
#include <vector>
#include <string>
#ifndef M_PI
#define M_PI 3.14
#endif
#if !defined(NDEBUG)
#define DBG(x) x
#else
#define DBG(x)
#endif
#define CONCAT_IMPL(x, y) x##y
#define CONCAT(x, y) CONCAT_IMPL(x, y)
#define ANON(x) CONCAT(x, __COUNTER__)
int main() { assert(1 == 1); DBG(int k = 0; (void)k;) return 0; }
