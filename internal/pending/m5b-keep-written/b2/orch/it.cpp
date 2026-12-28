#include <cerastes.h>
#include <vector>
int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::vector<int>::iterator); }
int main() { return f(); }
