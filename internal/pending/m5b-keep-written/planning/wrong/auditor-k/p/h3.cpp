#include <cerastes.h>
#include "inc/twice.h"
#define SECOND 1
#include "inc/twice.h"
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
int main() { return f(1); }
