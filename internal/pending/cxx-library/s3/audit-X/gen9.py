import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
P='''#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include <map>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
'''
F=' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == %d) '
def fn(ty,v,pre=''): return 'int f(int n)'+F%v+'{ '+pre+'return (int)sizeof('+ty+'); }\n'
NE='noexcept(imaxabs(k))'
p={}
# local declarations that bring a template in
p['u_block_dir']=P+fn('pair<short, conditional_t<'+NE+', int, char>>',4,'using namespace std; ')
p['u_block_decl']=P+fn('pair<short, conditional_t<'+NE+', int, char>>',4,'using std::pair, std::conditional_t; ')
p['u_ns_decl']=P+'namespace app { using std::pair; using std::conditional_t; }\n'+fn('app::pair<short, app::conditional_t<'+NE+', int, char>>',4)
p['u_ns_dir']=P+'namespace app { using namespace std; }\n'+fn('app::pair<short, app::conditional_t<'+NE+', int, char>>',4)
p['u_cls']=P+'struct Q { int v; using P = std::pair<short, std::conditional_t<'+NE+', int, char>>; };\n'+fn('Q::P',4)
p['u_tmpl_own']=P+'template <class T> using Own = std::pair<short, T>;\n'+fn('Own<std::conditional_t<'+NE+', int, char>>',4)
p['u_typeof']=P+fn('std::pair<short, __typeof__(std::conditional_t<'+NE+', int, char>)>',4)
p['u_typeof2']=P+'typedef __typeof__(std::conditional_t<'+NE+', int, char>) TT;\n'+fn('std::pair<short, TT>',4)
p['u_undertype']=P+'enum E : int { a };\n'+fn('std::pair<short, __underlying_type(E)>',8)
p['u_local_struct']=P+fn('std::pair<short, LS>',4,'struct LS { char c[noexcept(k) ? 4 : 1]; }; ')
p['u_unnamed']=P+'typedef struct { char c[(int)std::is_trivial<SC>()]; } UU;\n'+fn('std::pair<short, UU>',4)
p['u_unnamed2']=P+'typedef struct { char c[std::is_trivial<SC>() ? 1 : 4]; } UU;\n'+fn('std::pair<short, UU>',4)
p['u_enumfix']=P+'enum E : std::conditional_t<(std::is_trivial<SC>()), char, int> { a };\n'+fn('std::pair<short, E>',4)
p['u_enumfix2']=P+'enum E : std::remove_const_t<std::conditional_t<(std::is_trivial<SC>()), char, int>> { a };\n'+fn('std::pair<short, E>',4)
p['u_enumfix3']=P+'enum E : std::remove_const_t<std::conditional_t<(std::is_trivial<SC>()), char, int>> { a };\n'+fn('E',1)
p['u_var']=P+'std::remove_const_t<std::conditional_t<(std::is_trivial<SC>()), unsigned char, int>> gv = 200;\nint f(int n)'+' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 44) { return (std::remove_const_t<std::conditional_t<(std::is_trivial<SC>()), unsigned char, int>>)300; }\n'
# everyday
p['ok_everyday']=P+'''enum class Side { left, right }; struct point { int x; }; struct sample { int v; };
namespace app { struct error { int code; }; typedef std::vector<error> errors; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
'''
p['ok_neg']=P+'typedef std::integral_constant<int, -1> M1;\nint f(int n)'+F%1+'{ return n; }\n'
p['ok_chr']=P+"typedef std::integral_constant<char, 'a'> M1;\nint f(int n)"+F%1+'{ return n; }\n'
p['ok_arrN']='#include <array>\n'+P+"constexpr int N = 4;\ntypedef std::array<int, N> M1;\nint f(int n)"+F%1+'{ return n; }\n'
p['ok_fclose']='#include <cstdio>\n'+P+"typedef std::unique_ptr<FILE, decltype(&fclose)> M1;\nint f(int n)"+F%1+'{ return n; }\n'
p['ok_varargs']=P+"typedef std::function<int(const char*, ...)> M1;\nint f(int n)"+F%1+'{ return n; }\n'
p['ok_nullptr']=P+"typedef std::map<std::string, std::vector<std::string::size_type>>::const_iterator M1;\ntypedef std::pair<std::nullptr_t, std::byte> M2;\nint f(int n)"+F%1+'{ return n; }\n'
p['ok_pname']=P+"typedef std::function<int(int count, const char* s)> M1;\nint f(int n)"+F%1+'{ return n; }\n'
p['ok_ownconst']=P+"constexpr int size = 4;\ntypedef std::vector<int> M1;\nstruct Buf { int size; };\ntypedef std::vector<Buf> M2;\nint f(int n)"+F%1+'{ return n; }\n'
p['ok_nmlim']='#include <limits>\n'+P+"int f(int n)"+F%1+'{ return n < std::numeric_limits<int>::max() && n > 0 ? 1 : 0; }\n'
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
