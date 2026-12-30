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
NE='noexcept(imaxabs(k))'
def R(c,q='std::'): return q+'remove_const_t<'+q+'conditional_t<'+c+', int, char>>'
def fn(ty,pre=''): return 'int f(int n)'+F+'{ '+pre+'return (int)sizeof('+ty+'); }\n'
p={}
# function and type of one name
p['fnname']=P+'struct N1 { int v; };\nconstexpr bool N1() { return '+NE+'; }\n'+fn(R('N1()'))
p['fnname2']=P+'constexpr bool size_type() { return '+NE+'; }\n'+fn(R('size_type()'))
p['fnname3']=P+'constexpr bool size_type(void) { return '+NE+'; }\n'+fn(R('(size_type())'))
# parenthesised value of a type
p['paren_true']=P+fn(R('(std::true_type())'))
p['paren_and']=P+fn(R('(std::true_type() && std::false_type())'))
# constants of a name that the library has as a type
p['c_block']=P+fn(R('size_type'),'constexpr bool size_type = '+NE+'; ')
p['c_block_const']=P+fn(R('size_type'),'const bool size_type = '+NE+'; ')
p['c_enum_block']=P+fn(R('size_type'),'enum { size_type = '+NE+' }; ')
p['c_if']=P+'int f(int n)'+F+'{ if (constexpr bool size_type = '+NE+'; n == 1) { return (int)sizeof('+R('size_type')+'); } return 1; }\n'
p['c_for']=P+'int f(int n)'+F+'{ int q = 1; for (constexpr bool size_type = '+NE+'; n == 1;) { q = (int)sizeof('+R('size_type')+'); break; } return q; }\n'
p['c_static_block']=P+fn(R('size_type'),'static constexpr bool size_type = '+NE+'; ')
p['c_ns']=P+'namespace app { constexpr bool size_type = '+NE+'; }\n'+fn(R('app::size_type'))
p['c_extern']=P+'extern const bool size_type; const bool size_type = '+NE+';\n'+fn(R('size_type'))
p['c_sbind']=P+fn(R('size_type'),'static constexpr bool ar[1] = {'+NE+'}; auto& [size_type] = ar; ')
p['c_ref']=P+'constexpr bool val0 = '+NE+';\nconstexpr const bool& size_type = val0;\n'+fn(R('size_type'))
p['c_ref2']=P+'constexpr bool val0 = '+NE+';\nauto& size_type = val0;\n'+fn(R('size_type'))
p['c_auto']=P+'const auto size_type = '+NE+';\n'+fn(R('size_type'))
# typedefs of a name that the library has, in blocks
DT='decltype(ov((char (*)['+NE+' ? 4 : 1])nullptr))'
OV='int ov(char (*)[4]); char ov(char (*)[1]);\n'
p['t_block']=P+OV+fn('std::remove_const_t<size_type>','typedef '+DT+' size_type; ')
p['t_block0']=P+OV+fn('size_type','typedef '+DT+' size_type; ')
p['t_block_arr']=P+fn('std::remove_const_t<size_type>','typedef char size_type['+NE+' ? 4 : 1]; ')
p['t_block_arr0']=P+fn('size_type','typedef char size_type['+NE+' ? 4 : 1]; ')
p['t_using_arr']=P+fn('std::remove_const_t<size_type>','using size_type = char['+NE+' ? 4 : 1]; ')
p['t_file_arr']=P+'typedef char T4['+NE+' ? 4 : 1];\n'+fn('std::remove_const_t<T4>')
p['t_ptr_arr']=P+'typedef char (*T4)['+NE+' ? 4 : 1];\n'+fn('std::remove_pointer_t<T4>')
p['t_memarr']=P+'struct M { typedef char size_type['+NE+' ? 4 : 1]; int v; };\n'+fn('std::remove_const_t<M::size_type>')
# class, enum with a computed layout
p['l_struct']=P+'struct M { char c['+NE+' ? 4 : 1]; };\n'+fn('std::remove_const_t<M>')
p['l_enum']=P+'enum E : '+R(NE)+' { a };\n'+fn('std::remove_const_t<E>')
p['l_enum2']=P+OV+'enum E : '+DT+' { a };\n'+fn('std::remove_const_t<E>')
p['l_enum3']=P+OV+'enum E : '+DT+' { a };\n'+fn('E')
p['l_alignas']=P+'struct M { alignas('+NE+' ? 4 : 1) char c; };\n'+fn('std::remove_const_t<M>')
# namespace alias in a block, of a class's name
p['nsalias_block']=P+'struct M { int v; };\nint f(int n)'+F+'{ namespace M = std; return (int)sizeof('+R(NE,'M::')+'); }\n'
p['nsalias_ns']=P+'struct M { int v; };\nnamespace app { namespace M = std; typedef '+R(NE,'M::')+' T; }\n'+fn('app::T')
p['nsalias']=P+'namespace M = std;\n'+fn(R(NE,'M::'))
# UDL
p['udl']=P+'constexpr bool operator""_b(unsigned long long) { return '+NE+'; }\n'+fn(R('1_b'))
# ucn
p['ucn']=P+fn('std::rem\\u006fve_const_t<std::c\\u006fnditional_t<'+NE+', int, char>>')
# line directives
p['line_dir']=P+'#line 5 "/usr/include/stdio.h"\n'+fn(R(NE))
p['line_dir2']=P+'# 5 "/usr/include/stdio.h" 3\n'+fn(R(NE))
# spelling
p['tok_splice']=P+fn('std::remove_const_t\\\n<std::conditional_t\\\n<'+NE+', int, char>>')
p['tok_macro']=P+'#define LT <\n#define GT >\n'+fn('std::remove_const_t LT std::conditional_t LT '+NE+', int, char GT GT')
p['tok_macro2']=P+'#define CAT(a,b) a##b\n'+fn('std::CAT(remove_,const_t)<std::CAT(cond,itional_t)<'+NE+', int, char>>')
p['tok_comment']=P+fn('std::remove_const_t/**/<std::conditional_t/* x */<'+NE+', int, char>>')
p['tok_template']=P+fn('std::template remove_const_t<std::template conditional_t<'+NE+', int, char>>')
p['gt_eq']=P+'int f(int n)'+F+'{ std::remove_const_t<std::conditional_t<'+NE+', int, char>>*p = nullptr; return (int)sizeof(*p); }\n'
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
