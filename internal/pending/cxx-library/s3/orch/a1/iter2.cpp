#include <vector>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
typedef std::vector<int>::iterator earlier;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::vector<decltype(hh(int{}, 1))>::iterator); }
