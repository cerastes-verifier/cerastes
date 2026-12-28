#include <cerastes.h>
#include <regex>
int f() CERASTES_ENSURES(r, r == 8) { int a[std::regex_constants::error_collate + 1] = {}; return (int)sizeof(a); }
int main() { return f(); }
