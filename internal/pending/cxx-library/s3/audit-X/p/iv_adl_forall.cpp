#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, forall<bool (*)(int, unsigned char, cerastes::seq<int>), unsigned char, cerastes::seq<int>>([](int i, unsigned char c, cerastes::seq<int> s) { return c == 1; }, n, cerastes::seq<int>(n))) { return 1; }
