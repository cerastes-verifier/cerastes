#include <utility>
#include <type_traits>
#include <debug/safe_sequence.h>
#include <rx4_z1_hdr_using_decl.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef __gnu_debug::_Equal_to<int> x1; typedef __gnu_debug::_Equal_to<char> x2;
struct circle { int r; };
enum class Shape { square = 3, circle = 5 };
struct Cfg { int k; };
Shape get(Cfg c);
namespace other { struct circ { int r; }; }
namespace q { using lib::E::circ; } typedef lib::tag<lib::buf<int(q::circ)>> V; struct mine { char a[sizeof(V)]; }; int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<mine, char>); }
