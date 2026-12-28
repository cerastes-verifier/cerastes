#include <cerastes.h>
#include <regex>
int g = 0;
constexpr int* q[3] = {&g, nullptr, &g};
int f() CERASTES_ENSURES(r, r == 1) { int* p = q[std::regex_constants::error_collate]; if (p == nullptr) { return 1; } return 0; }
int main() { return f(); }
