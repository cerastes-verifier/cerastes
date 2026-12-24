#include <cerastes.h>
CERASTES_PURE int tag(int*) { return 1; }
CERASTES_PURE int tag(const int*) { return 2; }
int main()
{
    int x = 0;
    int* p = &x;
    CERASTES_CHECK(tag(&x) == 1);
    return *p;
}
