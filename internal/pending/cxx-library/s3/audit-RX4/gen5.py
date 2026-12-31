import os
A=os.path.dirname(os.path.abspath(__file__)); src=open(A+"/gen4.py").read(); exec(src[:src.index('w("y1_comma')])
H='extern "C" int abs(int); namespace lib { enum class E { circ = 1 + noexcept(abs(0)) }; template <int N> struct buf { char a[N]; }; template <class T> struct tag { char a; }; template <> struct tag<buf<1>> { int a; }; }'
w("z1_hdr_using_decl","struct circ { int r; }; namespace q { using lib::E::circ; typedef lib::tag<lib::buf<int(circ)>> V; }","sizeof(q::V)",4,H)
w("z2_hdr_using_enum","struct circ { int r; }; namespace q { using enum lib::E; typedef lib::tag<lib::buf<int(circ)>> V; }","sizeof(q::V)",4,H)
w("z3_hdr_literal","namespace q { typedef lib::tag<lib::buf<1>> V; }","sizeof(q::V)",4,H)
w("z4_prog_eq","namespace q { using decltype(get(Cfg { .k = 1 }))::circle; typedef lib::tag<lib::buf<int(circle)>> V; }","sizeof(q::V)",1,H)
w("z5_prog_using","namespace q { using Shape::circle; typedef lib::tag<lib::buf<int(circle)>> V; }","sizeof(q::V)",1,H)
w("z6_std_dir","#include <rx4_z6b.h>\nusing namespace std;\n typedef libz::same<int> w1; typedef libz::same<char> w2;\nstruct mine { char a[sizeof(same<"+C+">)]; };","sizeof(mine)",4,H)
open(A+"/fx/rx4_z6b.h","w").write("#pragma GCC system_header\nnamespace libz { template <class T> struct same { T a; }; } namespace std { using namespace libz; }\n")
w("z7_hdr_using_in_hdr","struct circ { int r; }; namespace q { typedef lib::tag<lib::buf<int(circ)>> V; }","sizeof(q::V)",4,H+" namespace q { using lib::E::circ; }")
