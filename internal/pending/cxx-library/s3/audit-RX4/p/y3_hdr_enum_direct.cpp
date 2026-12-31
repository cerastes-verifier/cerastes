#include <utility>
#include <type_traits>
#include <debug/safe_sequence.h>
#include <rx4_y3_hdr_enum_direct.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef __gnu_debug::_Equal_to<int> x1; typedef __gnu_debug::_Equal_to<char> x2;
struct circle { int r; };
enum class Shape { square = 3, circle = 5 };
struct Cfg { int k; };
Shape get(Cfg c);

int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)lib::E::circ; }
