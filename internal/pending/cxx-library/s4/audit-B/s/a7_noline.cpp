#include <cerastes.h>
#include <cstddef>
#include <climits>
#define CAT(a, b) a##b
 long x = CAT(__cpp_const, expr);
int main() { return 0; }
