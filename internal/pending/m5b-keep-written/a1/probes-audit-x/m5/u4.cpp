#include <cerastes.h>
enum class E { a };
CERASTES_REQUIRES(1 == 1) using enum E;
int f() { [[cerastes::check(1 == 2)]] using enum E; return (int)a; }
