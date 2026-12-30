import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
P='''#include <utility>
#include <type_traits>
#include <memory>
%s#include <cerastes.h>
extern "C" long imaxabs(long);
int k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
typedef std::pointer_traits<int*>::rebind<int> e7; typedef std::pointer_traits<int*>::rebind<char> e8;
'''
F=''' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) '''
F4=F.replace('r == 1','r == 4')
G='int g(long (*)(long) noexcept); char g(long (*)(long));\n'
C='noexcept(imaxabs(k)), int, char'
R='remove_const_t<conditional_t<'+C+'>>'
p={}
p['b_decl']=P%''+G+'int f(int n)'+F+'{ return (int)sizeof(std::remove_const_t<decltype(g(imaxabs))>); }\n'
p['b_decl0']=P%''+G+'int f(int n)'+F+'{ return (int)sizeof(decltype(g(imaxabs))); }\n'
p['op_conv2']=P%''+'using namespace std;\nstruct S1 { int m; operator remove_const_t<decltype(noexcept(imaxabs(k)) ? 1 : 2)>() const; };\nint f(int n)'+F+'{ return n; }\n'
p['op_conv3']=P%''+G+'using namespace std;\nstruct S1 { int m; operator remove_const_t<decltype(g(imaxabs))>() const { return 1; } };\nint f(int n)'+F+'{ S1 s{1}; return (int)sizeof(s.operator remove_const_t<decltype(g(imaxabs))>()); }\n'
p['ns_attr_a']=P%''+'namespace [[gnu::visibility("default")]] std { typedef '+R+' T; }\nint f(int n)'+F+'{ return (int)sizeof(std::T); }\n'
p['ns_attr_b']=P%''+'namespace __attribute__((visibility("default"))) std { typedef '+R+' T; }\nint f(int n)'+F+'{ return (int)sizeof(std::T); }\n'
p['ns_attr_c']=P%''+'namespace std __attribute__((visibility("default"))) { typedef '+R+' T; }\nint f(int n)'+F+'{ return (int)sizeof(std::T); }\n'
p['ns_attr_d']=P%''+'namespace [[maybe_unused]] std { typedef '+R+' T; }\nint f(int n)'+F+'{ return (int)sizeof(std::T); }\n'
p['ns_attr_e']=P%''+'namespace std [[deprecated]] { typedef '+R+' T; }\nint f(int n)'+F+'{ return (int)sizeof(std::T); }\n'
p['ns_attr_f']=P%''+'namespace [[]] std { typedef '+R+' T; }\nint f(int n)'+F+'{ return (int)sizeof(std::T); }\n'
p['ns_plain']=P%''+'namespace std { typedef '+R+' T; }\nint f(int n)'+F+'{ return (int)sizeof(std::T); }\n'
p['spec_a']=P%'#include <functional>\n'+'struct Node { int v; };\ntemplate <> struct std::hash<Node> { int z; typedef '+R+' T; };\nint f(int n)'+F+'{ return (int)sizeof(std::hash<Node>::T); }\n'
p['spec_b']=P%'#include <functional>\n'+'struct Node { int v; };\ntemplate <> struct std::hash<Node>;\nint f(int n)'+F+'{ return 1; }\n'
p['spec_var']=P%''+'struct Node { int v; };\ntemplate <> inline constexpr bool std::is_same_v<Node, int> = sizeof('+R+') == 1;\nint f(int n)'+F+'{ return std::is_same_v<Node, int>; }\n'
p['friend_lib']=P%''+'struct S1 { int m; friend void std::terminate(); };\nint f(int n)'+F+'{ return 1; }\n'
p['rebind_top']=P%''+G+'typedef std::pointer_traits<int*>::rebind<decltype(g(imaxabs))> T;\nint f(int n)'+F+'{ return (int)sizeof(*(T)nullptr); }\n'
p['rebind_in']=P%''+'int f(int n)'+F+'{ std::pointer_traits<int*>::rebind<'+R.replace('remove','std::remove').replace('cond','std::cond')+'> p = nullptr; return (int)sizeof(*p); }\n'
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
