#include <cerastes.h>
cerastes_seq(int) mk(int n);
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, old<cerastes::seq<int>>(cerastes::seq<int>(n)).size() == 1) { return 1; }
