#include <vector>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
typedef std::pair<short, int> e1; typedef std::pair<short,char> e2;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, decltype(hh(int{}, 1))>::second_type) + 4; }
