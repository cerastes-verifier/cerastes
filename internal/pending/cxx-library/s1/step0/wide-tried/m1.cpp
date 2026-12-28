#include <string_view>
#include <type_traits>
#include <cerastes.h>
struct S { char a[1 + (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff"))]; };
int main() { S s{}; CERASTES_CHECK(sizeof(s.a) == 2); return 0; }
