#include <cerastes.h>
#include <regex>
int f() CERASTES_ENSURES(r, r == 4) { int a[std::regex_constants::error_ctype]; return (int)sizeof(a); }
int main() { return f(); }
