#include <string_view>
#include <type_traits>
#include <cerastes.h>
constexpr int cmp() { return __builtin_wmemcmp(L"a", L"\xffffffff", 1); }
int main() { CERASTES_CHECK(cmp() == -1); return 0; }
