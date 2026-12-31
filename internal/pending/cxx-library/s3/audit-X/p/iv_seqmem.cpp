#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, cerastes::seq<int>(n).first<unsigned char>(257).size() == 1) { return 1; }
