import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
P='''#include <utility>
#include <type_traits>
#include <memory>
#include <functional>
#include <ranges>
#include <compare>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
'''
F=' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == %d) '
def fn(ty,v,pre=''): return 'int f(int n)'+F%v+'{ '+pre+'return (int)sizeof('+ty+'); }\n'
TR='(std::is_standard_layout<std::unique_ptr<int>>())'
p={}
p['sl_pair']=P+fn('std::pair<short, std::conditional_t<'+TR+', int, char>>',4)
p['sl_rc']=P+fn('std::remove_const_t<std::conditional_t<'+TR+', int, char>>',1)
# a library constant's name in front of a list in a list
p['less_cmp']=P+fn('std::remove_const_t<std::conditional_t<(std::strong_ordering::less < 0), int, char>>',4)
p['less_cmp2']=P+fn('std::remove_const_t<std::conditional_t<std::strong_ordering::less < nullptr, int, char>>',4)
# a file the driver takes for a system file
p['hdr']='#include "zz_hdr.h"\n'+P.replace('#include <cerastes.h>','')+fn('T9',1)
open(A+'zz_hdr.h','w').write('#pragma once\n#include <type_traits>\n#include <cerastes.h>\ntypedef std::remove_const_t<int> hearlier; typedef std::remove_const_t<char> hearlier2;\nextern "C" long imaxabs(long);\nextern long k;\ntypedef std::remove_const_t<std::conditional_t<noexcept(imaxabs(k)), int, char>> T9;\n')
# contracts, ghost code, default arguments, enumerators
C='std::remove_const_t<std::conditional_t<noexcept(imaxabs(k)), int, char>>'
p['w_contract']=P+'int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == (int)sizeof('+C+')) { return 1; }\n'
p['w_check']=P+'int f(int n)'+F%1+'{ CERASTES_CHECK(sizeof('+C+') == 1); return n; }\n'
p['w_defarg']=P+'int g(int x = (int)sizeof('+C+')) CERASTES_ENSURES(r, r == x) { return x; }\nint f(int n)'+F%1+'{ return g(); }\n'
p['w_enum']=P+'enum E { a = sizeof('+C+') };\nint f(int n)'+F%1+'{ return a; }\n'
p['w_case']=P+'int f(int n)'+F%1+'{ switch (n) { case sizeof('+C+'): return 1; default: return 4; } }\n'
p['w_bound']=P+'int f(int n)'+F%1+'{ char q[sizeof('+C+')] = {0}; q[0] = 0; return (int)sizeof(q); }\n'
p['w_cast']=P+'int f(int n)'+' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 65) '+'{ return ('+C+')65; }\n'
p['w_global']=P+'int gl = sizeof('+C+');\n int f(int n)'+F%1+'{ return n; }\n'
p['w_sa']=P+'static_assert(sizeof('+C+') >= 1);\nint f(int n)'+F%1+'{ return n; }\n'
p['w_sa_first']='#include <type_traits>\n#include <cerastes.h>\nextern "C" long imaxabs(long);\nlong k;\nstatic_assert(sizeof('+C+') >= 1);\n'+fn('std::remove_const_t<char>',1)
p['w_sa_first2']='#include <type_traits>\n#include <cerastes.h>\nextern "C" long imaxabs(long);\nlong k;\n'+fn('std::remove_const_t<char>',1)
p['w_sa_lambda']=P+'static_assert([] { return sizeof('+C+') >= 1; }());\nint f(int n)'+F%1+'{ return n; }\n'
p['w_macro_sa']=P+'#define static_assert(x) x\nint f(int n)'+F%1+'{ return (int)static_assert(sizeof('+C+')); }\n'
p['w_vla']=P+'int f(int n)'+F%1+'{ int q = 0; (void)q; typedef '+C+' T; T t = 1; return (int)sizeof t; }\n'
p['w_alias']=P+'using T = '+C+';\n'+fn('T',1)
p['w_trailing']=P+'auto g(int n) -> '+C+' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return 1; }\nint f(int n)'+F%1+'{ return (int)sizeof(g(1)); }\n'
p['w_retdecl']=P+C+' g(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return 1; }\nint f(int n)'+F%1+'{ return g(1); }\n'
p['w_gnu_attr']=P+'__attribute__((unused)) typedef '+C+' T;\n'+fn('T',1)
# (v)
V='#include <type_traits>\n#include <utility>\n#include <cerastes.h>\nint hh(char*, int); char hh(long, long);\nstruct SC { const int c; };\n'
p['v_plain']=V+'int g(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1);\nint g(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1);\nint f(int n)'+F%1+'{ return n; }\n'
L='typedef const decltype(hh(int{}, 1)) L;\n'
p['v_L']=V+L+'int g(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1);\nint g(int n) CERASTES_REQUIRES(n == 1 && (int (*)(L))nullptr == nullptr) CERASTES_ENSURES(r, r == 1);\nint f(int n)'+F%1+'{ return n; }\n'
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
