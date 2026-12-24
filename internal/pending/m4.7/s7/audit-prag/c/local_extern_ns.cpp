#include <cerastes.h>
namespace n { int x = 0; int f() { x = 1; { extern int x; x = 2; } CERASTES_CHECK(x == 1); return x == 1 ? 0 : 1; } }
int main() { return n::f(); }
