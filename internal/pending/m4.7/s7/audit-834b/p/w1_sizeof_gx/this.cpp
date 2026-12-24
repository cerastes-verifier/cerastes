#include <cerastes.h>
#include <limits>
#include <type_traits>
#include <climits>
static int gx;
[[cerastes::pure]]  int f(int x) { return x + (int)sizeof(gx); }
int main() { return gx; }
