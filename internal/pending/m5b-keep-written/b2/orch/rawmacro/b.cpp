#include <cerastes.h>
unsigned long f() CERASTES_ENSURES(r, r == 4) { char b[sizeof(R"(a
b)")]; return sizeof(b); }
int main() { return (int)f(); }
