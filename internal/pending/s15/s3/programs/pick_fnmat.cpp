#include <string>
#include <cerastes.h>

static int g;
static int h;
static int inc(int x) { return x == 0 ? 1 : 0; }
static int dec(int x) { return x == 0 ? 2 : 0; }
typedef int (*fn)(int);
static const fn K[1][2] = {{(sizeof(std::string) == 24) ? inc : dec, dec}};
int main() { CERASTES_CHECK(K[0][0] == inc); return 0; }
