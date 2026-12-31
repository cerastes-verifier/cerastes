#include <cerastes.h>
typedef bool (*FP)(int, unsigned char);
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, cerastes::forall<FP, unsigned char>([](int i, unsigned char c) { return c == 1; }, n)) { return 1; }
