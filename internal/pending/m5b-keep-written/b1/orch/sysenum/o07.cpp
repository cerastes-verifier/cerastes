#include <cerastes.h>
#include <regex>
#define EC std::regex_constants::error_collate
int g = 0;
struct B { int* a[3]; }; constexpr B b = {{&g, nullptr, &g}}; int f() CERASTES_ENSURES(r, r == 1) { int* p = b.a[EC]; if (p == nullptr) { return 1; } return 0; }
int main() { return f(); }
