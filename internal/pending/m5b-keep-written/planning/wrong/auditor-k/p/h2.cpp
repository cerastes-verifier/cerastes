#include <string_view>
#include <cerastes.h>
#include "inc/pragma.h"
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
int main() { return f(1); }
