#include <utility>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
typedef std::pair<short, int> earlier;
int g(std::pair<short, int>*) CERASTES_ENSURES(r, r == 1);
int g(std::pair<short, char>*) CERASTES_ENSURES(r, r == 2);
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return g((std::pair<short, decltype(hh(int{}, 1))>*)nullptr); }
