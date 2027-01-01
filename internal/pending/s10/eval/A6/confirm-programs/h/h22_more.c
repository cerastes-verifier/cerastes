#include <cerastes.h>
enum { A = 1 << 31 };
struct T { int a[(1 << 31) < 0 ? 1 : 2]; };
int g = 32767 * 65538;
int main(void) { return 0; }
