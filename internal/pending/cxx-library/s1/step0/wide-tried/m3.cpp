#include <string_view>
#include <type_traits>
#include <cerastes.h>
int main() { char a[sizeof(char[1 + (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff"))])] = {}; a[1] = 1; return a[1]; }
