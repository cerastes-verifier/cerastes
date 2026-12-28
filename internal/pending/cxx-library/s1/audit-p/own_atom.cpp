#include <cerastes.h>
CERASTES_PURE bool cerastes_string(const char* s)
{
    return true;
}
#include <cstring>
unsigned long f(const char* p) CERASTES_REQUIRES(p != nullptr)
{
    return std::strlen(p);
}
int main() { return 0; }
