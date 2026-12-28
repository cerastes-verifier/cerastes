#include <cerastes.h>
enum class E { a };
struct S { CERASTES_REQUIRES(1 == 1) using enum E; };
