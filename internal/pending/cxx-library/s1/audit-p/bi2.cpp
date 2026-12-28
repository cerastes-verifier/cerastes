#include <cstdlib>
#include <cerastes.h>
int f()
{
    int* p = static_cast<int*>(std::malloc(sizeof(int)));
    __builtin_free(p);
    __builtin_free(p);
    return 0;
}
int main() { return 0; }
