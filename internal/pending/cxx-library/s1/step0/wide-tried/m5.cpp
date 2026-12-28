#include <string_view>
#include <type_traits>
#include <cerastes.h>
struct S { int b : 2 + (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff")); };
int main() { S s{}; s.b = 3; return s.b; }
