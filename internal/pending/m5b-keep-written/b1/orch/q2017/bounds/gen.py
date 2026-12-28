import itertools, pathlib
D = pathlib.Path(__file__).parent
# form -> (element type text, array declarator suffix, initializer template with {v}, subscript, bound name)
ORD = {"int1": "3", "ctypedef": "3", "matrix": "3", "bool": "true", "enum": "E::three", "typedef": "3", "member": "3"}
CMP = {"int1": 'std::string_view("c").compare("a")', "ctypedef": 'std::string_view("c").compare("a")', "matrix": 'std::string_view("c").compare("a")', "bool": '(std::string_view("c").compare("a") == 2)',
       "enum": 'static_cast<E>(std::string_view("c").compare("a"))', "typedef": 'std::string_view("c").compare("a")',
       "member": 'std::string_view("c").compare("a")'}
DROP = {"int1": '3 + (int)std::string_view("abc").find(\'c\') * 0', "ctypedef": '3 + (int)std::string_view("abc").find(\'c\') * 0', "matrix": '3 + (int)std::string_view("abc").find(\'c\') * 0', "bool": '(1 + (int)std::string_view("abc").find(\'c\') * 0) == 1',
        "enum": 'static_cast<E>(3 + (int)std::string_view("abc").find(\'c\') * 0)', "typedef": '3 + (int)std::string_view("abc").find(\'c\') * 0',
        "member": '3 + (int)std::string_view("abc").find(\'c\') * 0'}
def decl(form, q, v):
    if form == "int1":
        return f"{q} int X[2] = {{2, {v}}};", "X[1]"
    if form == "ctypedef":
        return f"using Arr = const int[2]; {q} Arr X = {{2, {v}}};", "X[1]"
    if form == "matrix":
        return f"{q} int X[2][2] = {{{{1, 2}}, {{{v}, 4}}}};", "X[1][0]"
    if form == "bool":
        return f"{q} bool X[2] = {{{v}, false}};", "X[0]"
    if form == "enum":
        return f"{q} E X[2] = {{E::one, {v}}};", "X[1]"
    if form == "typedef":
        return f"using Arr = int[2]; {q} Arr X = {{2, {v}}};", "X[1]"
    if form == "member":
        return f"{q} P X[2] = {{{{1}}, {{{v}}}}};", "X[1].x"
for form in ORD:
    for q in ["constexpr", "const"]:
        for place in ["global", "static", "auto"]:
            for val, table in [("ord", ORD), ("cmp", CMP), ("drop", DROP)]:
                d, sub = decl(form, q, table[form])
                pre = ""
                if d.startswith("using"):
                    pre, d = d.split("; ", 1)
                    pre += ";\n"
                if place == "static":
                    d = "static " + d
                head = "#include <cerastes.h>\n#include <string_view>\nenum class E { zero, one, two, three, four };\nstruct P { int x; };\n" + pre
                use = f"  int a[(int){sub} + 1];\n  a[0] = 0;\n  return (int)(sizeof(a) / sizeof(a[0])) + a[0];\n"
                if place == "global":
                    src = head + d + "\nint f()\n{\n" + use + "}\n"
                else:
                    src = head + "int f()\n{\n  " + d + "\n" + use + "}\n"
                (D / f"{form}_{q}_{place}_{val}.cpp").write_text(src)
