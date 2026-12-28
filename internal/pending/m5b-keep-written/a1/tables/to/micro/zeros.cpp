enum class E { a };
typedef int* P;
bool gb{};
int x = int{};
struct S { int x; };
S gs = S();
int f(E e = E{}) { return int{} + static_cast<int>(e); }
int g() { P p = P(); P q = P{}; int r = f(); int z = 0; z = {}; static int st{}; return r + (p == nullptr) + (q != nullptr) + z + st + int{} + static_cast<int>(E{}); }
