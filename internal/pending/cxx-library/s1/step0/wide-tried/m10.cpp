#include <string_view>
#include <type_traits>
#include <cerastes.h>
int main() { constexpr int c = __builtin_wmemcmp(L"a", L"\xffffffff", 1); CERASTES_CHECK(c == -1); return 0; }
