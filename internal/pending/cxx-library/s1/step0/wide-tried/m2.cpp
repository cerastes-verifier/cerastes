#include <string_view>
#include <type_traits>
#include <cerastes.h>
char g[1 + (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff"))];
int main() { CERASTES_CHECK(sizeof(g) == 2); return 0; }
