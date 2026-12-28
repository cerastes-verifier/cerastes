#include <string_view>
#include <cerastes.h>
int main() { bool b = requires { requires (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff")); }; CERASTES_CHECK(b); return 0; }
