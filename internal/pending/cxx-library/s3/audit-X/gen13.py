import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
P='''#include <limits>
#include <span>
#include <utility>
#include <type_traits>
#include <cerastes.h>
struct SC { const int c; };
typedef std::remove_const_t<int> e1; typedef std::remove_const_t<unsigned char> e2; typedef std::remove_const_t<char> e4;
typedef std::type_identity_t<int> e5; typedef std::type_identity_t<unsigned char> e6; typedef std::pair<short, int> e7; typedef std::pair<short, char> e8;
'''
F=' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == %d) '
p={}
CMP='std::numeric_limits<unsigned char>::is_signed < std::is_trivial<SC>()'
p['cs_cast']=P+'int f(int n)'+F%1+'{ return (int)static_cast<std::remove_const_t<std::conditional_t<'+CMP+', unsigned char, int>>>(n * 257 - 256); }\n'
p['cs_cast1']=P+'int f(int n)'+F%1+'{ return (int)sizeof(static_cast<std::remove_const_t<std::conditional_t<'+CMP+', unsigned char, int>>>(n)); }\n'
p['cs_ctl']=P+'int f(int n)'+F%1+'{ return (int)sizeof(std::remove_const_t<std::conditional_t<'+CMP+', unsigned char, int>>); }\n'
p['cs_pair']=P+'int f(int n)'+F%4+'{ return (int)sizeof(*static_cast<std::pair<short, std::conditional_t<'+CMP+', char, int>>*>(nullptr)); }\n'
p['cs_pairT']=P+'int f(int n)'+F%4+'{ return (int)sizeof(*static_cast<std::pair<short, std::conditional_t<'+CMP+', char, int>>*>(nullptr)); }\n'
p['cs_nested']=P+'int f(int n)'+F%1+'{ return (int)sizeof(std::remove_const_t<std::type_identity_t<std::conditional_t<'+CMP+', char, int>>>); }\n'
# the same without a type whose value the compilers dispute: numeric_limits<..>::is_signed < T()
p['cs_span']=P+'int f(int n)'+F%1+'{ return (int)sizeof(static_cast<std::remove_const_t<std::conditional_t<std::span<int>::extent < std::is_trivial<SC>(), int, char>>>(n)); }\n'
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
