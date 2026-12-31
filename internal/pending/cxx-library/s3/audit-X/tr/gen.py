import sys
one="is_void is_null_pointer is_integral is_floating_point is_array is_enum is_union is_class is_function is_pointer is_reference is_object is_scalar is_compound is_member_pointer is_const is_volatile is_trivial is_trivially_copyable is_standard_layout is_empty is_polymorphic is_abstract is_final is_aggregate is_signed is_unsigned is_bounded_array is_unbounded_array has_unique_object_representations is_default_constructible is_trivially_default_constructible is_nothrow_default_constructible is_copy_constructible is_trivially_copy_constructible is_nothrow_copy_constructible is_nothrow_move_constructible is_copy_assignable is_trivially_copy_assignable is_nothrow_copy_assignable is_destructible is_trivially_destructible is_nothrow_destructible has_virtual_destructor is_swappable is_nothrow_swappable is_invocable is_nothrow_invocable is_arithmetic is_fundamental".split()
two="is_constructible is_trivially_constructible is_nothrow_constructible is_assignable is_convertible is_nothrow_convertible is_same is_base_of is_invocable is_nothrow_invocable is_layout_compatible is_pointer_interconvertible_base_of".split()
types="int,char,__int128,unsigned __int128,float,long double,_Float128X,wchar_t,bool,void,S1,S2,S3,U1,E1,E2,E3,SF,SLD,SA,SC,SV,int *,void *,int[3],int[],S1[2],int(int),int(int) noexcept,int(*)(int) noexcept,int &,int &&,const int,const S1,volatile S1,volatile int,std::pair<int; int>,std::pair<short; char>,std::vector<int>,std::string,std::vector<bool>,std::tuple<int>,std::array<int; 0>,std::less<int>,std::allocator<int>,std::nullptr_t,std::byte,int S1::*,Fwd *,std::function<int(int)>,std::unique_ptr<int>,std::optional<int>,std::mutex,std::atomic<int>".replace(' ;',';').split(',')
types=[t.replace(';',',') for t in types if t!='_Float128X']
pre='''#include <type_traits>
#include <utility>
#include <vector>
#include <string>
#include <tuple>
#include <array>
#include <functional>
#include <memory>
#include <optional>
#include <mutex>
#include <atomic>
#include <cstddef>
struct S1 { int v; }; struct S2 { char c; int v; }; struct S3 { int a[3]; S2 s; }; union U1 { int i; char c; }; enum E1 { a1 }; enum class E2 : char { a2 }; enum E3 : bool { a3 };
struct SF { float f; }; struct SLD { long double d; }; struct SA { char c[3]; }; struct SC { const int c; }; struct SV { volatile int v; }; struct Fwd;
'''
ex=[]
for t in one:
    for ty in types: ex.append('std::%s<%s>'%(t,ty))
for t in two:
    for x in types:
        for y in types: ex.append('std::%s<%s, %s>'%(t,x,y))
bad=set(l.strip() for l in open(sys.argv[2])) if len(sys.argv)>2 else set()
ex=[e for e in ex if e not in bad]
mode=sys.argv[1]
if mode=='probe':  # value or -1 when ill-formed: one macro each through a file per expression is slow; use line numbers of errors
    print(pre)
    for e in ex: print('constexpr bool x%d = %s::value;'%(ex.index(e) if 0 else 0,e) if 0 else 'static_assert(%s::value || true);'%e)
if mode=='print':
    print(pre+'#include <cstdio>\nint main(){')
    for e in ex: print('std::printf("%%d %s\\n", (int)%s::value);'%(e,e))
    print('}')
if mode=='assert':
    vals=[l.split(' ',1) for l in open(sys.argv[3]).read().splitlines()]
    print(pre)
    for v,e in vals: print('static_assert(%s::value == %s);'%(e,v))
if mode=='arr':
    print(pre+'#include <cstdio>\nconstexpr bool v[] = {')
    for e in ex: print('%s::value,'%e)
    print('};\nint main(){for(bool b: v) std::putchar(b?49:48);}')
if mode=='edg':
    r=open(sys.argv[3]).read().strip()
    print(pre)
    for e,c in zip(ex,r): print('static_assert(%s::value == %s);'%(e,'true' if c=='1' else 'false'))
