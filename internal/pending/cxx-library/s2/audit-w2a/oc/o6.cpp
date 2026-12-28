#include <cstdlib>
#include <cstring>
#include <string>
int id(int x) [[cerastes::ensures(r, r == x)]] { return x; }
int f(int *p) [[cerastes::requires(cerastes::owns(*p))]] [[cerastes::ensures(cerastes::owns(*p) && *p == 1)]] { *p = 1; return id(0); }
int main() { return id(0); }
