import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
P='''#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
'''
F=''' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) '''
F4=F.replace('r == 1','r == 4')
NE='noexcept(imaxabs(k))'
def R(c,q='std::'): return q+'remove_const_t<'+q+'conditional_t<'+c+', int, char>>'
def fn(ty,pre='',F=F): return 'int f(int n)'+F+'{ '+pre+'return (int)sizeof('+ty+'); }\n'
p={}
# the diff's own: sizes of library classes
p['s_attr_pair']=P+'namespace [[]] std { typedef pair<short, conditional_t<'+NE+', int, char>> T; }\n'+fn('std::T',F=F4)
p['s_attr_pair2']=P+'namespace [[maybe_unused]] std { typedef pair<short, conditional_t<'+NE+', int, char>> T; }\n'+fn('std::T',F=F4)
p['s_attr_fn']=P+'namespace [[]] std { inline int g(int n)'+F4+'{ return (int)sizeof(pair<short, conditional_t<'+NE+', int, char>>); } }\nint f(int n)'+F4+'{ return std::g(n); }\n'
p['s_ctl']=P+fn('std::pair<short, std::conditional_t<'+NE+', int, char>>',F=F4)
p['s_using_exists']=P+'using std::pair __attribute__((using_if_exists)); using std::conditional_t __attribute__((using_if_exists));\n'+fn('pair<short, conditional_t<'+NE+', int, char>>',F=F4)
p['s_using_attr']=P+'using std::pair [[]]; using std::conditional_t [[]];\n'+fn('pair<short, conditional_t<'+NE+', int, char>>',F=F4)
p['s_using_attr0']=P+'[[]] using std::pair; [[]] using std::conditional_t;\n'+fn('pair<short, conditional_t<'+NE+', int, char>>',F=F4)
p['s_using_dir_attr']=P+'[[]] using namespace std;\n'+fn('pair<short, conditional_t<'+NE+', int, char>>',F=F4)
p['s_using_dir_attr2']=P+'using namespace std __attribute__((strong));\n'+fn('pair<short, conditional_t<'+NE+', int, char>>',F=F4)
p['s_using_dir_ext']=P+'__extension__ using namespace std;\n'+fn('pair<short, conditional_t<'+NE+', int, char>>',F=F4)
p['s_inline_ns']=P+'namespace std { inline namespace [[]] q9 { typedef pair<short, conditional_t<'+NE+', int, char>> T; } }\n'+fn('std::T',F=F4)
p['s_ns_first']='namespace std { }\n'+P+'namespace std { typedef pair<short, conditional_t<'+NE+', int, char>> T; }\n'+fn('std::T',F=F4)
p['s_paren_int128']=P+fn(R('(std::is_integral<__int128>())'))
p['s_paren_int128b']=P+fn('std::pair<short, std::conditional_t<(std::is_integral<__int128>()), int, char>>',F=F4)
p['s_struct_member']=P+'struct M { std::pair<short, std::conditional_t<'+NE+', int, char>> *p; };\n'+fn('*((M*)nullptr)->p',F=F4)
p['s_pair_bound']=P+'typedef char L4[noexcept(k) ? 4 : 1];\n'+fn('std::pair<short, L4>',F=F4)
p['s_pair_struct']=P+'struct M { char c[noexcept(k) ? 4 : 1]; };\n'+fn('std::pair<short, M>',F=F4)
p['s_pair_enum']=P+'enum E : '+R('(std::is_integral<__int128>())')+' { a };\n'+fn('std::pair<short, E>',F=F4)
p['s_ctad']=P+fn('std::pair((short)1, (std::conditional_t<'+NE+', int, char>)1)',F=F4)
p['s_ctad2']=P+fn('std::pair((short)1, \'a\')',F=F4)
p['s_ctad3']=P+'typedef decltype(std::pair((short)1, \'a\')) T;\n'+fn('T',F=F4)
p['s_typename']=P+fn('typename std::pair<short, typename std::conditional_t<'+NE+', int, char>>',F=F4)
p['s_cls_colon']=P+'struct std_ { int v; };\n'+fn('::std::pair<short, ::std::conditional_t<'+NE+', int, char>>',F=F4)
p['s_new']=P+fn('std::pair<short, std::conditional_t<'+NE+', int, char>>[3]',F=F.replace('r == 1','r == 12'))
p['s_ptr']=P+'int f(int n)'+F4+'{ std::pair<short, std::conditional_t<'+NE+', int, char>>* p = nullptr; return (int)sizeof(*p); }\n'
p['s_param']=P+'int g(const std::pair<short, std::conditional_t<'+NE+', int, char>>& p)'+' CERASTES_ENSURES(r, r == 4) '+'{ return (int)sizeof(p); }\nint f(int n)'+F+'{ return n; }\n'
# defines the later namings through a declarator with nested-name
p['s_deduced_auto']=P+'int f(int n)'+F4+'{ auto p = (std::pair<short, std::conditional_t<'+NE+', int, char>>*)nullptr; return (int)sizeof(*p); }\n'
# (iv)
H='#include <cerastes.h>\n'
p['iv_adl_old']=H+'cerastes_seq(int) mk(int n);\nint f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, old<cerastes::seq<int>>(cerastes::seq<int>(n)).size() == 1) { return 1; }\n'
p['iv_old']=H+'int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == cerastes::old<unsigned char>(n)) { return 1; }\n'
p['iv_adl_forall']=H+'int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, forall<bool (*)(int, unsigned char, cerastes::seq<int>), unsigned char, cerastes::seq<int>>([](int i, unsigned char c, cerastes::seq<int> s) { return c == 1; }, n, cerastes::seq<int>(n))) { return 1; }\n'
p['iv_adl_forall0']=H+'int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, forall([](int i, int c, cerastes::seq<int> s) { return c == 1; }, n, cerastes::seq<int>(n))) { return 1; }\n'
p['iv_forall_expl']=H+'typedef bool (*FP)(int, unsigned char);\nint f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, cerastes::forall<FP, unsigned char>([](int i, unsigned char c) { return c == 1; }, n)) { return 1; }\n'
p['iv_owns']=H+'int f(int* q, int n) CERASTES_REQUIRES(cerastes::owns<int>(*q)) CERASTES_ENSURES(r, cerastes::owns(*q)) { return 1; }\n'
p['iv_macro']=H+'#define OLD(T) old<T>\nint f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == cerastes::OLD(unsigned char)(n)) { return 1; }\n'
p['iv_nsalias']=H+'namespace c9 = cerastes;\nint f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == c9::old<unsigned char>(n)) { return 1; }\n'
p['iv_using']=H+'namespace app { using cerastes::old; }\nint f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == app::old<unsigned char>(n)) { return 1; }\n'
p['iv_seqmem']=H+'int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, cerastes::seq<int>(n).first<unsigned char>(257).size() == 1) { return 1; }\n'
p['iv_ns']=H+'namespace cerastes { inline int f2(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == old<unsigned char>(n)) { return 1; } }\nint f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return 1; }\n'
p['iv_ns_attr']=p['iv_ns'].replace('namespace cerastes','namespace [[]] cerastes')
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
