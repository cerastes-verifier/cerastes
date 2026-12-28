#include <string>
#include <cerastes.h>

static int g;
static int* T[2] = {(int*)(sizeof(std::string) - 24), &g};
int main() { int* p = T[0]; CERASTES_CHECK(p == nullptr); return 0; }
