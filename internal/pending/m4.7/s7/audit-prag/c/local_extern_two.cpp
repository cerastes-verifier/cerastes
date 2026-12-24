#include <cerastes.h>
extern "C" int gg;
int gg = 0;
int main() { gg = 1; { extern int gg; gg = 2; } CERASTES_CHECK(gg == 1); return gg == 1 ? 0 : 1; }
