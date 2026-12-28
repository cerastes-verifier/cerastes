#include <cstdlib>
int main()
{
    int* p = static_cast<int*>(std::malloc(sizeof(int)));
    if (p == nullptr) { return 0; }
    *p = 1;
    std::free(p);
    std::free(p);
    return 0;
}
