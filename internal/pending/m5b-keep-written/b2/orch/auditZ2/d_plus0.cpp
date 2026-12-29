#include <cerastes.h>
#include <regex>
int g(int k) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(unsigned k) CERASTES_ENSURES(r, r == 2) { return 2; }
int main() CERASTES_ENSURES(r, r == 1) { return g(decltype(+std::regex_constants::syntax_option_type(0))(3)); }
