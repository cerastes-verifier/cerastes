#include <cerastes.h>
int f(int* q, int n) CERASTES_REQUIRES(cerastes::owns<int>(*q)) CERASTES_ENSURES(r, cerastes::owns(*q)) { return 1; }
