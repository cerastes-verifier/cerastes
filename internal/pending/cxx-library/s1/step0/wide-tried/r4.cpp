#include <string_view>
#include <cerastes.h>
using A = char[1 + (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff"))];
int main() { A a = {}; a[1] = 1; return a[1]; }
