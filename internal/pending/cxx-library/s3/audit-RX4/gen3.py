import os
A=os.path.dirname(os.path.abspath(__file__))
P="struct circle { int r; };\nenum class Shape { square = 3, circle = 5 };\n"
Q="typedef std::array<char, int(circle)> V;\n"
def w(n,body,hdr=None,ret="sizeof(V)",val=5,ty="std::array<char, 9>"):
    if hdr is not None: open(f"{A}/fx/rx4_{n}.h","w").write("#pragma GCC system_header\n"+hdr+"\n")
    open(f"{A}/p/{n}.cpp","w").write("#include <array>\n#include <vector>\n#include <atomic>\n#include <charconv>\n#include <cerastes.h>\n"+body+f"\nint f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == {val}) {{ return (int){ret}; }}\n")
def ns(using,extra=""): return P+extra+"namespace q { "+using+"\n"+Q+"}\nusing V = q::V;"
def nsn(using,extra=""): return P+extra+"namespace q { "+using+"\n"+Q+"}\ntypedef q::V V;"
w("w00_plain_ctl",nsn("using Shape::circle;"))
w("w01_eq",nsn("using decltype(Shape(e = Shape::square))::circle;","extern Shape e;\n"))
w("w01b_eq2",nsn("using decltype(Shape { Shape(e = Shape::square) })::circle;","extern Shape e;\n"))
w("w01c_decltype",nsn("using decltype(Shape::square)::circle;"))
w("w02_semi",nsn("using decltype([] { return Shape::square; }())::circle;"))
w("w03_ucn","struct \u00e9t { int r; };\nenum class Shape { square = 3, \u00e9t = 5 };\nnamespace q { using Shape::\\u00e9t;\ntypedef std::array<char, int(\u00e9t)> V; }\ntypedef q::V V;")
w("w03b_ucn_rev","struct \u00e9t { int r; };\nenum class Shape { square = 3, \u00e9t = 5 };\nnamespace q { using Shape::\u00e9t;\ntypedef std::array<char, int(\\u00e9t)> V; }\ntypedef q::V V;")
w("w04_hdr_using",P+"#include <rx4_w04_hdr_using.h>\nnamespace q { "+Q+"}\ntypedef q::V V;",hdr="namespace q { using Shape::circle; }")
w("w04b_hdr_using_enum",P+"#include <rx4_w04b_hdr_using_enum.h>\nnamespace q { "+Q+"}\ntypedef q::V V;",hdr="namespace q { using enum Shape; }")
w("w05_macro","#define U using Shape::circle\n"+nsn("U;"))
w("w05b_paste","#define U(a, b) using Shape::a##b\n"+nsn("U(cir, cle);"))
w("w05c_enum","#define E enum Shape\n"+nsn("using E;"))
w("w06_hdr_enum_using",("struct circle { int r; };\n#include <rx4_w06_hdr_enum_using.h>\n")+"namespace q { using Shape::circle;\n"+Q+"}\ntypedef q::V V;",hdr="enum class Shape { square = 3, circle = 5 };")
w("w06b_hdr_enum_using_enum",("struct circle { int r; };\n#include <rx4_w06b_hdr_enum_using_enum.h>\n")+"namespace q { using enum Shape;\n"+Q+"}\ntypedef q::V V;",hdr="enum class Shape { square = 3, circle = 5 };")
w("w07_memorder","struct release { int r; };\nnamespace q { using std::memory_order::release;\ntypedef std::array<char, int(release)> V; }\ntypedef q::V V;",val=3)
w("w08_own_braces","struct circle { int r; };\nenum class Shape { circle = 5, n = sizeof(std::array<char, int(circle)>) };",ret="Shape::n")
w("w08b_own_braces_ns","struct circle { int r; };\nnamespace p { enum class Shape { circle = 5, n = sizeof(std::array<char, int(circle)>) }; }",ret="p::Shape::n")
w("w08c_externcpp","struct circle { int r; };\nextern \"C++\" { enum class Shape { circle = 5, n = sizeof(std::array<char, int(circle)>) }; }",ret="Shape::n")
w("w08d_digraph","struct circle { int r; };\nnamespace p <% enum class Shape <% circle = 5, n = sizeof(std::array<char, int(circle)>) %>; %>",ret="p::Shape::n")
w("w09_reopened","struct circle { int r; };\nenum class Shape : int;\nenum class Shape : int { square = 3, circle = 5 };\nnamespace q { using ::Shape::circle;\n"+Q+"}\ntypedef q::V V;")
w("w10_two_enums","struct circle { int r; };\nenum class Shape { circle = 5 };\nnamespace q { enum Other { circle = 5 };\n"+Q+"}\ntypedef q::V V;")
w("w11_attr_eq",nsn("using Shape::circle [[gnu::unused]], Shape::square;"))
w("w12_alias_in_ns",nsn("using A = Shape; using A::circle;"))
w("w13_computed_enum",'extern "C" int abs(int);\nstruct circle { int r; };\nenum class Shape { circle = 1 + noexcept(abs(0)) };\n'+"namespace q { using decltype(Shape::circle)::circle;\n"+Q+"}\ntypedef q::V V;",val=1)
w("w14_vec_accept","struct circle { int r; };\nenum class Shape { circle = 5 };\ntypedef std::vector<circle> VV;",ret="sizeof(VV*)",val=8)
