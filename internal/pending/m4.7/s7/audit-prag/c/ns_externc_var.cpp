#include <cerastes.h>
namespace a { extern "C" int g; }
namespace b { extern "C" int g; }
extern "C" { int g = 0; }
int main() { a::g = 1; b::g = 2; CERASTES_CHECK(a::g == 1); return a::g == 1 ? 0 : 1; }
