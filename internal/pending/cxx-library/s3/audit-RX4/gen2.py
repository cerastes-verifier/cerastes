import os
A=os.path.dirname(os.path.abspath(__file__))
T="template <class T> struct same { T a; };"
C="decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))"
X="typedef same<int> x1; typedef same<char> x2;"
M="struct mine { char a[sizeof(same<"+C+">)]; };"
R="int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(mine); }"
c={
"u1_unnamed":("","namespace { "+T+" }",X,M),
"u2_inline":("","inline namespace v1 { "+T+" }",X,M),
"u3_inline_unnamed":("","inline namespace v1 { namespace { "+T+" } }",X,M),
"u4_unnamed_using":("","namespace zz { "+T+" } namespace { using zz::same; }",X,M),
"u5_unnamed_dir":("","namespace zz { "+T+" } namespace { using namespace zz; }",X,M),
"u6_prog_inline":("inline namespace v1 { struct q; }","inline namespace v1 { "+T+" }",X,M),
"u7_qualified":("","namespace { "+T+" }","typedef ::same<int> x1; typedef ::same<char> x2;",M.replace("same","::same")),
"u8_direct":("","namespace { "+T+" }",X,""),
"u9_innermost":("","namespace app { namespace { "+T+" } }","using namespace app; "+X,M),
"u10_global":("",T,X,M),
}
for n,(b,h,m,u) in c.items():
    open(f"{A}/fx/rx4_{n}.h","w").write("#pragma GCC system_header\n"+h+"\n")
    r=R if u else R.replace("sizeof(mine)","sizeof(same<"+C+">)")
    open(f"{A}/p/{n}.cpp","w").write(f"{b}\n#include <rx4_{n}.h>\n#include <cerastes.h>\nextern \"C\" int abs(int);\nint  pick(char (*)[1]);\nchar pick(char (*)[2]);\n{m}\n{u}\n{r}\n")
