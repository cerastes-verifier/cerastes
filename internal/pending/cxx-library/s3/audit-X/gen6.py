import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
P='''#include <utility>
#include <type_traits>
#include <cerastes.h>
struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
'''
F=' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == %d) '
def fn(ty,v,pre=''): return 'int f(int n)'+F%v+'{ '+pre+'return (int)sizeof('+ty+'); }\n'
p={}
p['tv_paren']=P+fn('std::remove_const_t<std::conditional_t<(std::is_trivial<SC>()), char, int>>',1)
p['tv_paren_and']=P+fn('std::remove_const_t<std::conditional_t<(std::is_trivial<SC>() && std::true_type()), char, int>>',1)
p['tv_value']=P+fn('std::remove_const_t<std::conditional_t<std::is_trivial<SC>::value, char, int>>',1)
p['tv_v']=P+fn('std::remove_const_t<std::conditional_t<std::is_trivial_v<SC>, char, int>>',1)
p['tv_type']=P+fn('std::remove_const_t<std::conditional_t<(std::is_trivial<SC>::type()), char, int>>',1)
p['tv_pair']=P+fn('std::pair<short, std::conditional_t<(std::is_trivial<SC>()), char, int>>',4)
p['tv_td']=P+'typedef std::is_trivial<SC> TT;\n'+fn('std::pair<short, std::conditional_t<(TT()), char, int>>',4)
p['tv_conj']=P+fn('std::pair<short, std::conditional_t<(std::conjunction<std::is_trivial<SC>>()), char, int>>',4)
p['tv_static']='#include <utility>\n#include <type_traits>\n#include <cerastes.h>\nstruct SC { const int c; };\n'+fn('std::pair<short, std::conditional_t<(std::is_trivial<SC>()), char, int>>',4)
p['tv_eval']=P+'int f(int n)'+F%1+'{ return std::is_trivial_v<SC> ? 1 : 0; }\n'
p['tv_enable']=P+fn('std::pair<short, std::common_type_t<char, std::conditional_t<(std::is_trivial<SC>()), char, int>>>',4)
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
