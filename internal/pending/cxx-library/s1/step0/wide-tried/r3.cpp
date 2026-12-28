#include <string_view>
#include <cerastes.h>
int main() { decltype(new char[1][1 + (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff"))]) p = nullptr; CERASTES_CHECK(sizeof(*p) == 2); return 0; }
