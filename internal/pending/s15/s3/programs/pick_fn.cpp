#include <string>
#include <cerastes.h>

static int g;
static int h;
static int inc(int x) { return x == 0 ? 1 : 0; }
static int dec(int x) { return x == 0 ? 2 : 0; }
typedef int (*fn)(int);
struct cmd { int id; fn run; };
static const cmd K[2] = {{1, (sizeof(std::string) == 24) ? inc : dec}, {2, dec}};
int main() { CERASTES_CHECK(K[0].run == inc); return 0; }
