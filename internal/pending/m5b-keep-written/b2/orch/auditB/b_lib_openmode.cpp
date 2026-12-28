#include <cerastes.h>
#include <ios>
char g(int);
int g(unsigned);
int f() CERASTES_ENSURES(r, r == 4) { char b[sizeof(g(std::ios_base::openmode{}))] = {}; return (int)sizeof(b); }
int main() { return f(); }
