#include <cstdlib>
__attribute__((noreturn)) void ex(int) { std::exit(9); }
void ey(int) {}
void ey() noexcept {}
int f();
int main() { return f(); }
