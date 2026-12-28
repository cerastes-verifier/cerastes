#include <string_view>
#include <cerastes.h>
struct S { int v; explicit(std::wstring_view(L"a") < std::wstring_view(L"\xffffffff")) S(int) : v(1) {} S(long) : v(2) {} };
int main() { S s = 0; CERASTES_CHECK(s.v == 2); return 0; }
