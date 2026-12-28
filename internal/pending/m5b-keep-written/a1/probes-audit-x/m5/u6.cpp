#include <cerastes.h>
enum class E { a };
int f() { { [[cerastes::check(1 == 2)]] using enum E; } { [[cerastes::invariant(1 == 2)]] [[maybe_unused]] using enum E; } return 1; }
