import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
P='''#include <utility>
#include <type_traits>
#include <chrono>
#include <vector>
#include <cerastes.h>
struct Node { int v; };
typedef std::pair<Node, long> e7;
long k;
'''
F=' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == %d) '
p={}
p['z_dur']=P+'using namespace std;\nint f(int n)'+F%1+'{ int duration = 5; return duration < 10 && n > 0 ? 1 : 0; }\n'
p['z_name_err']='#include <vector>\n#include <cerastes.h>\nstruct data { int v; };\ntypedef std::vector<data> Rows;\nint f(int n)'+F%1+'{ return n; }\n'
p['z_name_time']='#include <vector>\n#include <locale>\n#include <cerastes.h>\nstruct id { int v; };\ntypedef std::vector<id> Rows;\nint f(int n)'+F%1+'{ return n; }\n'
p['z_attr_cerastes']=P+'namespace [[]] cerastes { typedef seq<decltype(k)> QQ; }\nint f(int n)'+F%1+'{ return n; }\n'
p['z_attr_gnu']=P+'namespace [[]] std { namespace chrono { typedef pair<Node, decltype(k)> QQ; } }\nint f(int n)'+F%16+'{ return (int)sizeof(std::chrono::QQ); }\n'
p['z_attr_nested']=P+'namespace [[]] std { typedef pair<Node, decltype(k)> QQ; } namespace std {}\nint f(int n)'+F%16+'{ return (int)sizeof(std::QQ); }\n'
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
