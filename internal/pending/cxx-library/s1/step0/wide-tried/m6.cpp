#include <string_view>
#include <type_traits>
#include <cerastes.h>
int main() { std::conditional_t<(std::wstring_view(L"a") < std::wstring_view(L"\xffffffff")), long, int> x = 0; CERASTES_CHECK(sizeof(x) == 8); return 0; }
