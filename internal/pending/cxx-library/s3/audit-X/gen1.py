import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
P='''#include <utility>
#include <type_traits>
#include <memory>
%s#include <cerastes.h>
extern "C" int abs(int);
int k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::conditional_t<true, int, char> e3; typedef std::conditional_t<false, int, char> e4;
typedef std::conditional<true, int, char>::type e3a; typedef std::conditional<false, int, char>::type e4a;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
typedef std::pointer_traits<int*>::rebind<int> e7; typedef std::pointer_traits<int*>::rebind<char> e8;
'''
F=''' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) '''
C='noexcept(abs(k)), int, char'
progs={
# D: injected class name through a base
'inj_cond': (P%'' + 'struct S1 : std::conditional<true, int, char> { int m; typedef conditional<'+C+'>::type T; };\nint f(int n)'+F+'{ return (int)sizeof(S1::T); }\n'),
'inj_pair': (P%'' + 'struct S1 : std::pair<short, char> { typedef pair<short, std::remove_const_t<char>> T0; };\nint f(int n)'+F+'{ return 1; }\n'),
'inj_static': (P%'' + 'struct S1 : std::conditional<true, int, char> { int m; static int g(int n)'+F+'{ return (int)sizeof(conditional<'+C+'>::type); } };\nint f(int n)'+F+'{ return S1::g(n); }\n'),
# member template of a base, unqualified and through the program's class
'mem_rebind_q': (P%'' + 'struct S1 : std::pointer_traits<int*> { int m; };\nint f(int n)'+F+'{ return (int)sizeof(*(S1::rebind<std::conditional<'+C+'>::type>)nullptr); }\n'),
'cls_q_nested': (P%'' + 'struct S1 : std::conditional<true, int, char> { int m; };\nint f(int n)'+F+'{ return (int)sizeof(S1::conditional<'+C+'>::type); }\n'),
'cls_q_typedef': (P%'' + 'struct S1 : std::conditional<true, int, char> { int m; };\ntypedef S1::conditional<'+C+'>::type T;\nint f(int n)'+F+'{ return (int)sizeof(T); }\n'),
# operator conversion with a using-directive
'op_conv': (P%'' + 'using namespace std;\nstruct S1 { int m; operator conditional_t<'+C+'>() const CERASTES_ENSURES(r, r == 1) { return 1; } };\nint f(int n)'+F+'{ S1 s{1}; return (int)sizeof(s.operator conditional_t<'+C+'>()); }\n'),
# attribute namespace
'ns_attr': (P%'' + 'namespace [[gnu::visibility("default")]] std { typedef conditional_t<'+C+'> T; }\nint f(int n)'+F+'{ return (int)sizeof(std::T); }\n'),
'ns_attr2': (P%'' + 'namespace __attribute__((visibility("default"))) std { typedef conditional_t<'+C+'> T; }\nint f(int n)'+F+'{ return (int)sizeof(std::T); }\n'),
'ns_attr3': (P%'' + 'namespace std __attribute__((visibility("default"))) { typedef conditional_t<'+C+'> T; }\nint f(int n)'+F+'{ return (int)sizeof(std::T); }\n'),
# specialization of a library template, unqualified names inside
'spec_hash': (P%'#include <functional>\n' + 'struct Node { int v; };\ntemplate <> struct std::hash<Node> { int z; typedef conditional_t<'+C+'> T; };\nint f(int n)'+F+'{ return (int)sizeof(std::hash<Node>::T); }\n'),
'spec_hash_fn': (P%'#include <functional>\n' + 'struct Node { int v; };\ntemplate <> struct std::hash<Node> { int z; static int g(int n)'+F+'{ return (int)sizeof(conditional_t<'+C+'>); } };\nint f(int n)'+F+'{ return std::hash<Node>::g(n); }\n'),
# control: qualified
'ctl_cond': (P%'' + 'int f(int n)'+F+'{ return (int)sizeof(std::conditional_t<'+C+'>); }\n'),
'ctl_pair': (P%'' + 'int f(int n)'+F.replace('r == 1','r == 4')+'{ return (int)sizeof(std::pair<short, std::conditional_t<'+C+'>>); }\n'),
}
for n,t in progs.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(progs))
