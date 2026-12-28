#include <cerastes.h>
#include <regex>
struct B { int a[3]; };
constexpr B b = {{7, 1, 7}};
int f() CERASTES_ENSURES(r, r == 1) { constexpr int x = b.a[std::regex_constants::error_collate]; return x; }
int main() { return f(); }
