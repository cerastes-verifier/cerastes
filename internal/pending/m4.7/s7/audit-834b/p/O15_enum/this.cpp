#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
enum class E { a = 3 }; enum F { b = 4 };
[[cerastes::pure]] int f(int x) { return x + (int)E::a + b; }
int main() { return 0; }
