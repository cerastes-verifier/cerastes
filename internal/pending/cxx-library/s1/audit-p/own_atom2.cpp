bool cerastes_string(const char* s);
#include <cstring>
#include <cerastes.h>
unsigned long f(const char* p) CERASTES_REQUIRES(p != nullptr)
{
    return std::strlen(p);
}
int main() { return 0; }
