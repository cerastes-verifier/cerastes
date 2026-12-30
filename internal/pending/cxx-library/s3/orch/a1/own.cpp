#include <cerastes.h>
template<class T> struct Box;
int hh(char*, int); char hh(long, long);
typedef Box<int> earlier;
int g(Box<int>*) CERASTES_ENSURES(r, r == 1);
int g(Box<char>*) CERASTES_ENSURES(r, r == 2);
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return g((Box<decltype(hh(int{}, 1))>*)nullptr); }
