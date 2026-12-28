#include <cerastes.h>
#define __sep , 7,
#define OTHER(a, b, ...) b
#define PICK(...) OTHER(__VA_ARGS__, 3, 0)
int f() CERASTES_ENSURES(r, r == 3) { return PICK("k"__sep); }
int main() { return f(); }
