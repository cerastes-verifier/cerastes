#include <cerastes.h>
[[unsequenced]] int b1(int x);
[[reproducible]] int b2(int x);
[[noreturn]] void b3(void);
[[nodiscard]] int b4(int x);
[[maybe_unused]] static int b5(int x) { return x; }
[[deprecated]] int b6(int x);
[[vendor::thing]] int b7(int x);
int main(void) { int x = 1; switch (x) { case 1: x = 2; [[fallthrough]]; default: break; } return 0; }
