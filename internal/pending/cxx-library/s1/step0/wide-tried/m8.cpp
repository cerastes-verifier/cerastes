#include <string_view>
#include <type_traits>
#include <cerastes.h>
int main() { switch (2) { case 1 + (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff")): return 1; default: return 0; } }
