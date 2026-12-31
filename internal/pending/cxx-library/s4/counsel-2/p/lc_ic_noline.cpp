#include <cerastes.h>
#include <string>
#include <type_traits>
int f() CERASTES_ENSURES(r, r == 606) { return static_cast<int>(sizeof(char[std::string().max_size() % 1000])); }
int main() { return f() == 606 ? 0 : 1; }
