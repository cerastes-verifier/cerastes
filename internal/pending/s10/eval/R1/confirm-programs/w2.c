#include <cerastes.h>
struct o { char c; long l; short s; };
int main(void)
{
    struct o v[2] = { { 1, 2, 3 }, { 4, 5, 6 } };
    struct o *p = &v[0];
    struct o *q = &v[1];
    { long long r_ = (long long)(q - p); CERASTES_CHECK(r_ == 2); }
    return 0;
}
