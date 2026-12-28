#include <string_view>
#include <cerastes.h>
static_assert(std::wstring_view(L"a") < std::wstring_view(L"\xffffffff"));
int main() { return 0; }
