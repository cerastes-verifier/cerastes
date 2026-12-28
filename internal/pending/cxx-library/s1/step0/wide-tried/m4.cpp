#include <string_view>
#include <type_traits>
#include <cerastes.h>
struct alignas(1 << (1 + (std::wstring_view(L"a") < std::wstring_view(L"\xffffffff")))) S { char c; };
int main() { CERASTES_CHECK(sizeof(S) == 4); return 0; }
