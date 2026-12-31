import os
A=os.path.dirname(os.path.abspath(__file__))
T="template <class T> struct same { T a; };"
C="decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))"
FWD="namespace lib { struct fwd; }"
USE="struct lib::fwd { char a[sizeof(same<"+C+">)]; };"
R="int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(lib::fwd); }"
X="typedef lib::same<int> x1; typedef lib::same<char> x2;"
cases={
# name: (before, header, middle, use)
"a_plain":(FWD,"namespace lib { "+T+" }",X,USE),
"b_nested_directive":(FWD,"namespace lib { namespace det { "+T+" } using namespace det; }",X,USE),
"b2_nested_only":("namespace lib { struct fwd; namespace det { struct in; } }","namespace lib { namespace det { "+T+" } }","typedef lib::det::same<int> x1; typedef lib::det::same<char> x2;","struct lib::det::in { char a[sizeof(same<"+C+">)]; }; struct lib::fwd { lib::det::in x; };"),
"c_inline":(FWD,"namespace lib { inline namespace v1 { "+T+" } }",X,USE),
"c2_inline_prog":("namespace lib { inline namespace v1 { struct fwd; } }","namespace lib { inline namespace v1 { "+T+" } }",X,USE),
"d_unnamed":(FWD,"namespace lib { namespace { "+T+" } }",X,USE),
"d2_unnamed_file":("namespace lib { struct fwd; }","namespace { "+T+" }","typedef same<int> x1; typedef same<char> x2;",USE),
"e_using_decl":(FWD+" ","namespace zz { "+T+" } namespace lib { using zz::same; }",X,USE),
"e2_using_dir":(FWD,"namespace zz { "+T+" } namespace lib { using namespace zz; }",X,USE),
"e3_using_dir_in_nested":("namespace lib { struct fwd; inline namespace v1 { } }","namespace zz { "+T+" } namespace lib { inline namespace v1 { using namespace zz; } }",X,USE),
"e4_using_decl_in_nested":("namespace lib { struct fwd; inline namespace v1 { } }","namespace zz { "+T+" } namespace lib { inline namespace v1 { using zz::same; } }",X,USE),
"f_externcpp":(FWD,'extern "C++" { namespace lib { extern "C++" { '+T+" } } }",X,USE),
"g_macro_hdr":(FWD,"#define BODY "+T+"\nnamespace lib { BODY }",X,USE),
"g2_macro_prog":(FWD+"\n#define BODY "+T,"namespace lib { BODY }",X,USE),
"g3_macro_open":(FWD+"\n#define OPEN namespace lib { "+T+" }","OPEN",X,USE),
"g4_macro_hdr_used_in_prog":(FWD,"#define OPEN namespace lib { "+T+" }","OPEN\n"+X,USE),
"h_redecl":("namespace lib { struct fwd; template <class T> struct same; }","namespace lib { "+T+" }",X,USE),
"h2_qual_def":("namespace lib { struct fwd; template <class T> struct same; }","template <class T> struct lib::same { T a; };",X,USE),
"i_spec_only":("namespace lib { struct fwd; "+T+" }","namespace lib { template <> struct same<long> { char a; }; }",X,USE),
"j_friend":("namespace lib { struct fwd; }","namespace lib { struct g { template <class T> friend struct same; }; } "+"template <class T> struct lib::same { T a; };",X,USE),
"k_alias":("namespace real { struct fwd; }","namespace real { "+T+" } namespace lib = real;",X,USE),
"k2_alias_prog":("namespace real { struct fwd; }","namespace real { "+T+" }","namespace lib = real;\n"+X,USE),
"l_within_app":("namespace app { namespace lib { struct fwd; }","namespace lib { "+T+" }","}\nnamespace lib = app::lib;\n"+X,USE),
"m_mine_nested":("namespace lib { namespace mine { struct fwd; } }","namespace lib { "+T+" }",X,"struct lib::mine::fwd { char a[sizeof(same<"+C+">)]; }; namespace lib { using mine::fwd; }"),
"n_enum":(FWD+" namespace lib { enum class E : int; }","namespace lib { "+T+" }",X,"enum class lib::E : int { a = sizeof(same<"+C+">) }; struct lib::fwd { char a[(int)lib::E::a]; };"),
"o_var":(FWD+" namespace lib { extern const int v; }","namespace lib { "+T+" }",X,"const int lib::v = sizeof(same<"+C+">); struct lib::fwd { char a[lib::v]; };"),
"p_header_using_global":("","namespace lib { "+T+" } using lib::same;",X,"struct mine { char a[sizeof(same<"+C+">)]; }; namespace lib { typedef mine fwd; }"),
"q_header_dir_global":("","namespace lib { "+T+" } using namespace lib;",X,"struct mine { char a[sizeof(same<"+C+">)]; }; namespace q { typedef mine fwd; } namespace lib2 = q;"),
"r_prog_dir_alias":(FWD,"namespace lib { "+T+" }",X+" namespace z = lib; using namespace z;","struct mine { char a[sizeof(same<"+C+">)]; };"),
"r2_prog_dir":(FWD,"namespace lib { "+T+" }",X+" using namespace lib;","struct mine { char a[sizeof(same<"+C+">)]; };"),
"r3_prog_dir_nested":("namespace app { namespace lib { struct fwd; } }","namespace app { namespace lib { "+T+" } }","using namespace app; "+X.replace("lib::","app::lib::")+" using namespace lib;","struct mine { char a[sizeof(same<"+C+">)]; };"),
"s_std_using":("namespace lib { struct fwd; }","#include <debug/safe_sequence.h>\nnamespace lib { using namespace __gnu_debug; }","typedef lib::_Equal_to<int> x1; typedef lib::_Equal_to<char> x2;","struct lib::fwd { char a[sizeof(_Equal_to<"+C+">)]; };"),
"t_typedef_only":(FWD+" "+T,"namespace lib { typedef int only; }","typedef same<int> x1; typedef same<char> x2;","struct lib::fwd { char a[sizeof(same<"+C+">)]; };"),
"u_baseclass":(FWD,"namespace lib { struct box { "+T+" }; }","typedef lib::box::same<int> x1; typedef lib::box::same<char> x2;","struct lib::fwd : lib::box { char a[sizeof(same<"+C+">)]; };"),
"v_alias_tmpl":(FWD,"namespace zz { "+T+" } namespace lib { template <class T> using same = zz::same<T>; }",X,USE),
}
for n,(b,h,m,u) in cases.items():
    open(f"{A}/fx/rx4_{n}.h","w").write("#pragma GCC system_header\n"+h+"\n")
    r=R
    if n[0]=="q" or n[0]=="r": r=R.replace("lib::fwd","mine")
    open(f"{A}/p/{n}.cpp","w").write(f"{b}\n#include <rx4_{n}.h>\n#include <cerastes.h>\nextern \"C\" int abs(int);\nint  pick(char (*)[1]);\nchar pick(char (*)[2]);\n{m}\n{u}\n{r}\n")
