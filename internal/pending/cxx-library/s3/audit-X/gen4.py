import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
P='''#include <utility>
#include <type_traits>
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <functional>
#include <numeric>
#include <bit>
#include <array>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
'''
F=''' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) '''
def fn(body): return 'int f(int n)'+F+'{ '+body+' }\n'
M='std::max<int>'
p={}
def a(n,t): p['ft_'+n]=P+t
a('eval',fn('return '+M+'(n, 1);'))
a('case',fn('switch (n) { case '+M+'(1, 0): return 1; default: return 0; }'))
a('bound',fn('int q['+M+'(1, 0)] = {n}; return q[0];'))
a('enumr','enum E { a = '+M+'(1, 0) };\n'+fn('return a;'))
a('constexpr','constexpr int c = '+M+'(1, 0);\n'+fn('return c;'))
a('const','const int c = '+M+'(1, 0);\n'+fn('return c;'))
a('cbool','constexpr bool c = std::has_single_bit<unsigned>(1U);\n'+fn('return c;'))
a('ifconstexpr',fn('if constexpr ('+M+'(1, 0) == 1) { return n; } else { return 0; }'))
a('discarded',fn('if constexpr (false) { return '+M+'(1, 0); } else { return n; }'))
a('unreach',fn('return n; '+M+'(1, 0);'))
a('iffalse',fn('if (false) { return '+M+'(1, 0); } return n;'))
a('voidname',fn('(void)&'+M+'; return n;'.replace('&'+M,'(const int& (*)(const int&, const int&))'+M)))
a('addrcmp',fn('return ('+'(const int& (*)(const int&, const int&))'+M+' != nullptr) ? 1 : 0;'))
a('addrinit','const int& (*pf)(const int&, const int&) = '+M+';\n'+fn('return n;'))
a('addrinit2','constexpr const int& (*pf)(const int&, const int&) = '+M+';\n'+fn('return n;'))
a('sizeofcall',fn('return sizeof('+M+'(1, 0)) == 4;'))
a('sizeofdeclval',fn('return sizeof(std::declval<char>()) == 1;'))
a('decltypedeclval','typedef decltype(std::declval<int>()) T;\n'+fn('return n;'))
a('decltypedeclval2',fn('typedef std::remove_reference_t<decltype(std::declval<int>())> T; T q = n; return q;'))
a('decltypename','typedef decltype('+M+'(1, 0)) T;\n'+fn('return n;'))
a('noexceptcall',fn('return noexcept('+M+'(1, 0));'))
a('noexceptswap',fn('return noexcept(std::declval<int>());'))
a('declnoexcept','void g() noexcept(noexcept(std::declval<int>()));\n'+fn('return n;'))
a('alignas','alignas('+M+'(4, 0)) int al;\n'+fn('return n;'))
a('defarg','int g(int x = '+M+'(1, 0)) CERASTES_ENSURES(r, r == x) { return x; }\n'+fn('return n;'))
a('defarg2','int g(int x = '+M+'(1, 0)) CERASTES_ENSURES(r, r == x) { return x; }\n'+fn('return g();'))
a('bitfield','struct B { unsigned b : '+M+'(3, 0); };\n'+fn('return n;'))
a('contract','int g(int n) CERASTES_REQUIRES(n == '+M+'(1, 0)) { return n; }\n'+fn('return n;'))
a('loopinv',fn('CERASTES_CHECK(n == '+M+'(1, 0)); return n;'))
a('move',fn('int q = std::move<int&>(n); return q;'))
a('forward',fn('int q = std::forward<int>(n); return q;'))
a('toint',fn('return std::to_integer<int>(std::byte{1});'))
a('addressof',fn('return *std::addressof<int>(n);'))
a('swap',fn('int q = 1; std::swap<int>(n, q); return q;'))
a('bitcast',fn('return std::bit_cast<int>(1U);'))
a('gcd','constexpr int c = std::gcd<int, int>(3, 2);\n'+fn('return c;'))
a('gettempl','constexpr int c = std::get<0>(std::array<int, 1>{1});\n'+fn('return c;'))
a('constp',fn('return __builtin_constant_p('+M+'(1, 0));'))
a('choose',fn('return true ? n : '+M+'(1, 0);'))
a('and',fn('return false && '+M+'(1, 0) ? 0 : n;'))
a('generic',fn('return _Generic(1, int: 1, default: '+M+'(1, 0));'))
a('tmplarg',fn('return (int)sizeof(std::array<char, '+M+'(1, 0)>);'))
a('tmplarg2',fn('return (int)sizeof(std::remove_const_t<std::array<char, '+M+'(1, 0)>>);'))
a('invoke_r',fn('return (int)sizeof(std::remove_const_t<std::invoke_result_t<int (*)(int), int>>) == 4;'))
a('usingd','using std::max;\n'+fn('return max<int>(1, 0);'))
a('lambda',fn('auto l = [](int x) { return '+M+'(x, 0); }; return n;'))
a('ghost','CERASTES_LEMMA(sizeof(std::declval<char>()) == 1)\n'+fn('return n;'))
a('trail','auto g(int x) -> decltype('+M+'(1, 0));\n'+fn('return n;'))
a('param','int g(decltype('+M+'(1, 0)) x);\n'+fn('return n;'))
a('requires',fn('return requires { std::max<int>(1, 0); };'))
a('requires2',fn('return requires (int x) { '+M+'(x, 0); };'))
a('assume',fn('[[assume('+M+'(1, 0) == 1)]]; return n;'))
a('alignofx',fn('return alignof(decltype(std::declval<char>()));'))
a('typeid',fn('return n; }\n#include <typeinfo>\nconst std::type_info& ti = typeid('+M+'(1, 0)); int g2() { return 1;'))
a('rangesmax',fn('return (int)sizeof(decltype(std::ranges::max)) == 1;'))
a('staticlocal',fn('static const int c = '+M+'(1, 0); return c;'))
a('newbound',fn('return n; }\nvoid g3() { int* q = new int['+M+'(1, 0)]; delete[] q;'))
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
