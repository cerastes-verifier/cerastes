import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
P='''#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
struct Node { int v; };
int ov(char (*)[4]); char ov(char (*)[1]);
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6; typedef std::pair<Node, char> e7;
'''
F=' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == %d) '
def fn(ty,v,pre=''): return 'int f(int n)'+F%v+'{ '+pre+'return (int)sizeof('+ty+'); }\n'
DT='decltype(ov((char (*)[noexcept(imaxabs(k)) ? 4 : 1])nullptr))'
CH='char[noexcept(imaxabs(k)) ? 4 : 1]'
C='std::remove_const_t<std::conditional_t<noexcept(imaxabs(k)), int, char>>'
p={}
p['dg_ctl']=P+fn('std::pair<Node, '+DT+'>',8)
p['dg_1']=P+fn('std::pair<::Node, '+DT+'>',8)
p['dg_2']=P+fn('std::pair<\t::Node, '+DT+'>',8)
p['dg_3']=P+'#define LT <\n'+fn('std::pair LT::Node, '+DT+'>',8)
p['dg_4']=P+fn('std::pair<::e5, '+DT+'>',12)
p['arr_ctl']=P+fn('std::pair<short, '+CH+'>',4)
p['arr_dg']=P+fn('std::pair<short, char<:noexcept(imaxabs(k)) ? 4 : 1:>>',4)
p['arr_t']=P+fn('std::remove_reference_t<char(&)[noexcept(imaxabs(k)) ? 4 : 1]>',1)
p['shr']=P+fn('std::pair<short, std::pair<short, std::remove_const_t<'+DT+'>>>',6)
p['g_ghost']=P+'int f(int n)'+F%1+'{ CERASTES_GHOST(int g = (int)sizeof('+C+')); CERASTES_CHECK(g == 1); return n; }\n'
p['g_pred']=P+'CERASTES_PURE int pf(int x) CERASTES_ENSURES(r, r == x) { return x * (int)sizeof('+C+'); }\nint f(int n)'+F%1+'{ return n; }\n'
p['g_dec']=P+'int f(int n)'+F%1+'{ int i = 0; CERASTES_INVARIANT(i <= (int)sizeof('+C+')) CERASTES_DECREASES(1 - i) while (i < 1) { ++i; } return n; }\n'
open(A+'zz_sys.h','w').write('#pragma GCC system_header\n#include <type_traits>\nextern "C" long imaxabs(long);\nextern long k;\ntypedef std::remove_const_t<int> hearlier; typedef std::remove_const_t<char> hearlier2;\ntypedef '+C+' T9;\n')
p['h_sys']='#include "zz_sys.h"\n#include <cerastes.h>\n'+fn('T9',1)
p['tp_type']=P+fn('std::pair<short, std::is_trivial<Node>::type>',4)
p['cv_ref']=P+fn('std::remove_reference_t<'+C+' &>',1)
p['td_int128']=P+fn('std::pair<short, __int128_t>',32)
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
