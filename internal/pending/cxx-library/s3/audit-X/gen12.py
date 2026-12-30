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
typedef std::pair<Node, long> e7; typedef std::type_identity_t<long> e8; typedef std::type_identity<long> e9; typedef std::type_identity_t<int(long)> e10;
typedef std::type_identity_t<void()> e11; typedef std::type_identity_t<void() noexcept> e12;
'''
F=' CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == %d) '
def fn(ty,v,pre=''): return 'int f(int n)'+F%v+'{ '+pre+'return (int)sizeof('+ty+'); }\n'
p={}
def a(n,ty,v,pre='',top=''): p['k_'+n]=P+top+fn(ty,v,pre)
a('ctl','std::pair<Node, decltype(k)>',16)
a('dg','std::pair<::Node, decltype(k)>',16)
a('dg2','std::pair<::Node,decltype(k)>',16)
a('first','std::pair<int, decltype(k)>::first_type',4)
a('shift','std::pair<int, decltype(k)>) >> 2 << (0',1) ; p['k_shift']=P+'int f(int n)'+F%4+'{ return (int)(sizeof(std::pair<int, decltype(k)>) >> 2); }\n'
a('gt','x',1); p['k_gt']=P+'int f(int n)'+F%1+'{ return sizeof(std::pair<int, decltype(k)>)>n; }\n'
a('block','std::pair<int, size_type>',16,'typedef decltype(k) size_type; ')
a('ns','std::pair<int, app::size_type>',16,'','namespace app { typedef decltype(k) size_type; }\n')
a('uns','std::pair<int, difference_type>',16,'using difference_type = __typeof__(k); ')
a('ptr','std::pair<int, value_type>',16,'typedef decltype(k) *value_type; ')
a('fnp','std::pair<int, value_type>',16,'typedef int (*value_type)(decltype(k)); ')
a('fnr','std::pair<int, value_type>',16,'typedef decltype(k) (*value_type)(int); ')
a('cst','std::pair<int, value_type>',16,'typedef const decltype(k) value_type; ')
a('chain','std::pair<int, value_type>',16,'typedef decltype(k) T0; typedef T0 value_type; ')
a('ref','std::pair<int, value_type>',16,'typedef decltype((k)) value_type; ')
a('noex','std::pair<int, value_type>',16,'typedef void (*value_type)() noexcept(noexcept(k)); ')
NX='typedef void FN() noexcept(noexcept(imaxabs(k)));\nchar ow(void (*)()); int ow(void (*)() noexcept);\n'
a('noex2','decltype(ow((std::type_identity_t<FN>*)nullptr))',1,'',NX)
a('noex3','decltype(ow((FN*)nullptr))',1,'',NX)
a('noex4','std::type_identity_t<FN*>',8,'',NX)
a('scoped','std::pair<int, value_type>',16,'{ typedef decltype(k) value_type; } typedef long value_type; ')
a('cls','std::pair<int, Node2>',16,'','struct Node2 { decltype(k) v; };\n')
a('enu','std::pair<int, E2>',16,'','enum E2 : decltype(k) { zz };\n')
a('redecl','std::pair<int, RT>',16,'','typedef long RT; typedef decltype(k) RT;\n')
a('redecl2','std::pair<int, RT>',16,'','typedef decltype(k) RT; typedef long RT;\n')
a('attr','std::pair<char, AT>',16,'','typedef long AT __attribute__((aligned(16)));\n')
a('vec','std::pair<char, VT>',32,'','typedef int VT __attribute__((vector_size(4 * 4)));\n')
a('mode','std::pair<char, MT>',16,'','typedef int MT __attribute__((mode(DI)));\n')
a('alignas','std::pair<char, ALS>',32,'','struct alignas(16) ALS { int v; };\n')
a('packed','std::pair<char, PKS>',6,'','struct __attribute__((packed)) PKS { char c; int v; };\n')
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
