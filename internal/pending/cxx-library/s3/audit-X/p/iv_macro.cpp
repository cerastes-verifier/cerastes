#include <cerastes.h>
#define OLD(T) old<T>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == cerastes::OLD(unsigned char)(n)) { return 1; }
