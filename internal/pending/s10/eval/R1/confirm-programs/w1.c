#include <cerastes.h>
enum e { E0, E1 };
enum en { N0 = -1, N1 };
struct s { char m; short h; int a[3]; char str[5]; };
int main(void)
{
    char c = 1;
    signed char sc = 1;
    unsigned char uc = 1;
    short sh = 1;
    unsigned short us = 1;
    int i = 1;
    unsigned u = 1;
    long l = 1;
    unsigned long ul = 1;
    long long ll = 1;
    bool b = 1;
    enum e ev = E1;
    enum en nv = N1;
    int arr[3] = {1, 2, 3};
    int *p = &arr[0];
    int *q = &arr[1];
    struct s st = {1, 2, {3, 4, 5}, {6, 7, 8, 9, 10}};
    struct s *ps = &st;
    { long long r_ = (long long)(sizeof(c + c)); CERASTES_CHECK(r_ == 5); }
    return 0;
}
