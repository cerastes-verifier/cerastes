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
D='std::disjunction<std::is_trivial<SC>, std::rank<int>>'
p['dj_vt']=P+fn(D+'::value_type',1)
p['dj_vt_rc']=P+fn('std::remove_const_t<'+D+'::value_type>',1)
p['dj_vt_pair']=P+fn('std::pair<char, '+D+'::value_type>',2)
p['dj_neg']=P+fn('std::pair<char, std::conjunction<std::negation<std::is_trivial<SC>>, std::rank<int>>::value_type>',2)
p['noparen_and']=P+fn('std::pair<short, std::conditional_t<std::is_trivial<SC>() && std::true_type(), char, int>>',4)
p['noparen_band']=P+fn('std::pair<short, std::conditional_t<bool(std::is_trivial<SC>() & std::true_type()), char, int>>',4)
p['noparen_mul']=P+fn('std::array<char, 1 + 1>',2) if 0 else P+fn('std::pair<short, std::conditional_t<bool((std::is_trivial<SC>())), char, int>>',4)
p['noparen_call']=P+fn('std::pair<short, std::conditional_t<std::is_trivial<SC>()(), char, int>>',4)
p['noparen_cast']=P+fn('std::pair<short, std::conditional_t<(bool)std::is_trivial<SC>(), char, int>>',4)
p['noparen_unary']=P+fn('std::pair<short, std::conditional_t<*std::is_trivial<SC>(), char, int>>',4)
p['arr_mul']='#include <array>\n'+P+fn('std::remove_const_t<std::array<char, (std::is_trivial<SC>()) * (std::is_trivial<SC>())>>',1)
p['ic_paren']=P+fn('std::integral_constant<int, (std::is_trivial<SC>())>::value_type',4)
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
