#include <string_view>
#include <type_traits>
#include <cerastes.h>
enum E : int { e = 1 + (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff")) };
int main() { CERASTES_CHECK(e == 2); return 0; }
