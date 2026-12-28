#include <cerastes.h>
#include <type_traits>
#include <vector>
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
void ey(int); void ez(); void en() noexcept;
__attribute__((noreturn)) void ex(int);
namespace m { int ex(int x) CERASTES_ENSURES(r, r == x) { return x; } int g() { return m::ex(1); } } typedef std::conjunction<std::bool_constant<__is_same(decltype(&ex), void (*)(int))>, std::allocator<long>>::value_type T;
int f() CERASTES_ENSURES(r, r == 1) { T t = 0; return pk(t); }
int main() { return f() == 1 ? 0 : 1; }
