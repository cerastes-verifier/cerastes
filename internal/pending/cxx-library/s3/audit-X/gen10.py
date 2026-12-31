import os
A=os.path.dirname(os.path.abspath(__file__))+"/p/"
V='''#include <type_traits>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
char gl(int (*)(const char)); long gl(int (*)(const int));
#define L const decltype(hh(int{}, 1))
#define M decltype(hh(int{}, 1))
%s
'''
def two(first,later,pre='',val=1): return V%pre+'int f(int n) CERASTES_ENSURES(r, r == '+first+');\nint f(int n) CERASTES_ENSURES(r, r == '+later+') { return %d; }\n'%val
p={}
p['v_ctl_same']=two('(int)sizeof(decltype(gl((int (*)(const int))nullptr)))','(int)sizeof(decltype(gl((int (*)(const int))nullptr)))')
p['v_L1']=two('(int)sizeof(decltype(gl((int (*)(const int))nullptr)))','(int)sizeof(decltype(gl((int (*)(L))nullptr)))')
p['v_castsz']=two('(int)sizeof((const int)65)','(int)sizeof((L)65)')
p['v_castsz_ctl']=two('(int)sizeof((const int)65)','(int)sizeof((const int)65)')
p['v_scast']=two('(int)sizeof(static_cast<const int>(65))','(int)sizeof(static_cast<L>(65))')
p['v_fcast']=two('(int)sizeof((const int)(65))','(int)sizeof(L(65))')
p['v_fcastM']=two('(int)sizeof((int)(65))','(int)sizeof(M(65))')
p['v_cast']=two('(const int)65','(L)65',val=65)
p['v_ret']=two('(int)sizeof(decltype(gr((const int (*)(int))nullptr)))','(int)sizeof(decltype(gr((L (*)(int))nullptr)))','char gr(const char (*)(int)); long gr(const int (*)(int));')
p['v_ret2']=two('(int)sizeof(((const int (*)(int))nullptr)(1))','(int)sizeof(((L (*)(int))nullptr)(1))')
p['v_nest']=two('(int)sizeof(decltype(gn((int (*)(int (*)(const int)))nullptr)))','(int)sizeof(decltype(gn((int (*)(int (*)(L)))nullptr)))','char gn(int (*)(int (*)(char))); long gn(int (*)(int (*)(int)));')
p['v_nestc']=two('(int)sizeof(decltype(gn((int (*)(int (* const)(const int)))nullptr)))','(int)sizeof(decltype(gn((int (*)(int (* const)(L)))nullptr)))','char gn(int (*)(int (*)(char))); long gn(int (*)(int (*)(int)));')
p['v_fntd']=two('(int)sizeof(decltype(gl((FA)nullptr)))','(int)sizeof(decltype(gl((FB)nullptr)))','typedef int (*FA)(const int); typedef int (*FB)(L);')
p['v_arrparam']=two('(int)sizeof(decltype(gp((int (*)(const int[3]))nullptr)))','(int)sizeof(decltype(gp((int (*)(L[3]))nullptr)))','char gp(int (*)(const char*)); long gp(int (*)(const int*));')
p['v_arrarr']=two('(int)sizeof(decltype(gp((int (*)(const int[][2]))nullptr)))','(int)sizeof(decltype(gp((int (*)(const int[][sizeof(M) == 4 ? 2 : 3]))nullptr)))','char gp(int (*)(const char(*)[2])); long gp(int (*)(const char (*)[3]));')
p['v_ptrarr']=two('(int)sizeof(decltype(gp((int (*)(int (* const)[2]))nullptr)))','(int)sizeof(decltype(gp((int (*)(int (* const)[sizeof(M) == 4 ? 2 : 3]))nullptr)))','long gp(int (*)(int(*)[2])); char gp(int (*)(int (*)[3]));')
p['v_list']=two('(int)sizeof(std::remove_const_t<int>)','(int)sizeof(std::remove_const_t<M>)')
p['v_td']=two('(int)sizeof(const int)','(int)sizeof(L)')
p['v_memptr']=two('(int)sizeof(decltype(gm((int (Q::*)(const int))nullptr)))','(int)sizeof(decltype(gm((int (Q::*)(L))nullptr)))','struct Q { int v; }; char gm(int (Q::*)(char)); long gm(int (Q::*)(int));')
for n,t in p.items(): open(A+n+'.cpp','w').write(t)
print(' '.join(p))
