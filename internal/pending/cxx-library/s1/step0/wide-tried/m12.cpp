#include <string_view>
#include <type_traits>
#include <cerastes.h>
struct S { char a[2 + __builtin_wmemcmp(L"a", L"\xffffffff", 1)]; };
int main() { S s{}; CERASTES_CHECK(sizeof(s.a) == 1); return 0; }
