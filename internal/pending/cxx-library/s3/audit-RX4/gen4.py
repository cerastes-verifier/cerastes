import os
A=os.path.dirname(os.path.abspath(__file__))
C="decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))"
PR='#include <utility>\n#include <type_traits>\n#include <debug/safe_sequence.h>\n%s#include <cerastes.h>\nextern "C" int abs(int);\nint  pick(char (*)[1]);\nchar pick(char (*)[2]);\ntypedef __gnu_debug::_Equal_to<int> x1; typedef __gnu_debug::_Equal_to<char> x2;\nstruct circle { int r; };\nenum class Shape { square = 3, circle = 5 };\nstruct Cfg { int k; };\nShape get(Cfg c);\n'
M="struct mine { char a[sizeof(_Equal_to<"+C+">)]; };"
def w(n,body,ret,val,hdr=None):
    inc=""
    if hdr: open(f"{A}/fx/rx4_{n}.h","w").write("#pragma GCC system_header\n"+hdr+"\n"); inc=f"#include <rx4_{n}.h>\n"
    open(f"{A}/p/{n}.cpp","w").write(PR%inc+body+f"\nint f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == {val}) {{ return (int){ret}; }}\n")
w("y1_comma_after_eq","namespace q { using decltype(get(Cfg { .k = 1 }))::square, __gnu_debug::_Equal_to;\n"+M+" }","sizeof(q::mine)",4)
w("y1b_ctl","namespace q { using Shape::square, __gnu_debug::_Equal_to;\n"+M+" }","sizeof(q::mine)",4)
w("y1c_eq_first","namespace q { using __gnu_debug::_Equal_to, decltype(get(Cfg { .k = 1 }))::square;\n"+M+" }","sizeof(q::mine)",4)
w("y1d_paren_eq","namespace q { using decltype(get(Cfg { .k = 1 }))::circle;\ntypedef __gnu_debug::_Equal_to<circle> E; }","sizeof(int)",4)
w("y2_enum_eq","namespace q { using decltype(get(Cfg { .k = 1 }))::circle;\ntypedef lib::buf<int(circle)> V; struct s { V b; }; }","sizeof(q::s)",5,"namespace lib { template <int N> struct buf { char a[N]; }; }")
w("y2b_enum_ctl","namespace q { using Shape::circle;\ntypedef lib::buf<int(circle)> V; struct s { V b; }; }","sizeof(q::s)",5,"namespace lib { template <int N> struct buf { char a[N]; }; }")
w("y2c_literal","namespace q { typedef lib::buf<5> V; struct s { V b; }; }","sizeof(q::s)",5,"namespace lib { template <int N> struct buf { char a[N]; }; }")
w("y2d_ptr","namespace q { using decltype(get(Cfg { .k = 1 }))::circle;\ntypedef lib::buf<int(circle)> V; }","sizeof(q::V*)",8,"namespace lib { template <int N> struct buf { char a[N]; }; }")
w("y2e_typearg","namespace q { using decltype(get(Cfg { .k = 1 }))::circle;\ntypedef lib::tag<lib::buf<int(circle)>> V; struct s { V b; }; }","sizeof(q::s)",4,"namespace lib { template <int N> struct buf { char a[N]; }; template <class T> struct tag { int a; }; template <> struct tag<buf<5>> { char a; }; }")
w("y3_hdr_enum_direct","","lib::E::circ",1,"extern \"C\" int abs(int); namespace lib { enum class E { circ = 1 + noexcept(abs(0)) }; }")
w("y3b_hdr_enum_list","struct circ { int r; }; namespace q { using lib::E::circ; typedef lib::tag<lib::buf<int(circ)>> V; struct s { V b; }; }","sizeof(q::s)",4,"extern \"C\" int abs(int); namespace lib { enum class E { circ = 1 + noexcept(abs(0)) }; template <int N> struct buf { char a[N]; }; template <class T> struct tag { char a; }; template <> struct tag<buf<1>> { int a; }; }")
w("y4_fn_type","namespace q { using decltype(get(Cfg { .k = 1 }))::circle;\ntypedef __gnu_debug::_Equal_to<int(circle)> E; }","sizeof(q::E*)",8)
