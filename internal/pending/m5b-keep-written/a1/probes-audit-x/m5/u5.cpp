#include <cerastes.h>
enum class E { a };
int f() { __attribute__((unused)) using enum E; return (int)a; }
struct S { int m; [[deprecated]] [[gnu::packed]] using enum E; int q; };
