p = "build/m4.5f3/s4/edg-backend-r7/tools/attack.py"
s = open(p).read()
assert "r7_alone_lone_squote" not in s
marker = ' ("name_paste_pstl",'
idx = s.index(marker)
end = s.index("\n]\n", idx)
new = []

def add(name, text, modes, want, extra=None):
    # text is a Python string; repr() makes the literal
    t = f" ({name!r}, {text!r}, {modes}, {want}" + (f", {extra}" if extra else "") + "),"
    new.append(t)

EAT = "#define EAT(...)\n"
CAT3 = "#define CAT3(a,b,c) a ## b ## c\n"
VIA = "#define VIA(...) EAT(__VA_ARGS__)\n#define EAT(...)\n#define N 7\n"
for nm, left in (("lone_squote", "'"), ("nonlone_squote", "'ab"), ("u8_squote", "u8'"), ("L_squote", "L'"), ("u_squote", "u'"),
                 ("U_squote", "U'"), ("lone_dquote", '"'), ("L_dquote", 'L"'), ("u8_dquote", 'u8"'), ("nonlone_dquote", '"ab')):
    add("r7_alone_" + nm, EAT + "int g = 0 EAT(" + left + "\n, 1);\nint z;\n", "both", "[2]")
SQ_RIGHT = '"x\' N \\" "'
DQ_RIGHT = '" N \\" "'
for nm, left, right in (("lone_squote", "'", SQ_RIGHT), ("nonlone_squote", "'ab", SQ_RIGHT), ("u8_squote", "u8'", SQ_RIGHT),
                        ("L_squote", "L'", SQ_RIGHT), ("lone_dquote", '"', DQ_RIGHT), ("L_dquote", 'L"', DQ_RIGHT)):
    add("r7_relex_" + nm, CAT3 + VIA + "int g = 0 VIA(CAT3(" + left + "\n, , " + right + "));\nint z;\n", "both", "[1, 6]")
add("r7_formed_quote", CAT3 + VIA + "#define LQ CAT3(0x1, , 'a')\n#define PASS(x, s) CAT3(x, , s)\nint g = 0 VIA(PASS(LQ, " + SQ_RIGHT + "));\nint z;\n", "both", "[1]")
add("r7_param_outers", "#define CAT3(a, b, c) a ## b ## c\nint z;\n", "both", "[1]")
add("r7_param_left_outer", "#define MK(a, b) a ## b ## post\nint z;\n", "both", "[1]")
add("r7_param_right_outer", "#define MK(a, b) pre ## a ## b\nint z;\n", "both", "[1]")
add("r7_literal_right_outer", "#define MK(b) pre ## b ## 1\nint z;\n", "both", "[1]")
add("r7_string_right_outer", '#define MK(b) pre ## b ## "s"\nint z;\n', "both", "[1]")
add("r7_punct_left_outer", "#define MK(b) ) ## b ## post\nint z;\n", "both", "[1]")
add("r7_stringized_outer", "#define MK(a, b) #a ## b ## post\nint z;\n", "both", "[1]")
add("r7_vaopt_outer", "#define MK(b, ...) pre ## b ## __VA_OPT__(x)\nint z;\n", ("c++20",), "[1, 1]")
add("r7_digraph", "#define MK(a, b) a %:%: b %:%: c\nint z;\n", "both", "[1]")
add("r7_chain_params", "#define MK(p, q) pre ## p ## q ## post\nint z;\n", "both", "[1, 1]")
add("r7_comment_between", "#define MK(a, b) a /* x */ ## /* y */ b /* z */ ## c\nint z;\n", "both", "[1]")
add("r7_splice_between", "#define MK(a, b) a \\\n ## b \\\n ## c\nint z;\n", "both", "[1]")
add("r7_variadic_middle", "#define MK(a, ...) pre ## __VA_ARGS__ ## post\nint z;\n", "both", "[1, 1]")
add("r7_named_variadic_middle", "#define MK(a, args...) pre ## args ## post\nint z;\n", "both", "[1, 1]")
add("r7_skipped_group", "#if 0\n#define CAT3(a,b,c) a##b##c\n#endif\nint z;\n", "both", "[2]")
add("r7_second_macro_use", "#define CAT3(a,b,c) a##b##c\n#define OUTER(x) CAT3(x, , z)\nint OUTER(y);\n", "both", "[1]")
add("r7_cmdline_used", "int CAT3(a, , b);\n", "both", "[1]", '["-DCAT3(a,b,c)=a##b##c"]')
add("r7_cmdline_unused", "int ab;\n", "both", "[]", '["-DCAT3(a,b,c)=a##b##c"]')
add("r7_cmdline_unterminated_used", "int x = Q 1;\n", "both", "[1]", '["-DQ=\'"]')
add("r7_system_elfw", "#include <link.h>\ntypedef ElfW(Addr) addr_t;\n", ("c23",), "[2]")
add("r7_skipped_apostrophe", "#if 0\ndon't\n#endif\nint z;\n", "both", "[2]")
add("r7_error_apostrophe", "#if 0\n#error don't\n#endif\nint z;\n", "both", "[2]")
add("r7_ok_ident_outers", "#define MK(b) pre ## b ## post\n#define OUTER(b) MK(b)\nint MK() = 1;\nint OUTER(_x) = 2;\n", "both", "[]")
add("r7_ok_ident_outers_chain", "#define MK3(p) pre ## p ## mid ## post\nint MK3() = 4;\nint MK3(_) = 5;\n", "both", "[]")
add("r7_ok_ident_outers_two_mids", "#define MK2(p, q) pre ## p ## mid ## q ## post\nint MK2(,) = 4;\nint MK2(_, _) = 5;\n", "both", "[]")
add("r7_ok_digraph_ident_outers", "#define MKD(b) pre %:%: b %:%: tail\nint MKD() = 1;\n", "both", "[]")
add("r7_ok_glibc_alias_shape", "#define ALIAS(f) __ ## f ## _alias\nint ALIAS(x) = 1;\n", "both", "[]")
add("r7_ok_two_operands", "#define CAT(a, b) a ## b\nint CAT(x, y) = 1;\nint CAT(, z) = 2;\nint CAT(w, ) = 3;\n", "both", "[]")
add("r7_ok_object_like_three", "#define OBJ a ## b ## c\nint z;\n", "both", "[]")
add("r7_ok_terminated_literals", "char c = '\"';\nconst char* s = \"it's\";\nchar d = 'a';\nint n = 1'000;\nconst char* t = \"a\\\"b\";\nchar e = '\\'';\n", "both", "[]")
add("r7_ok_prefixed_literals", "int a = L'a';\nconst char* s = u8\"x\";\nint b = u'b';\n", "both", "[]")
add("r7_exception_forms_counter", "#define MK(p) __COUN ## p ## TER__\nint x = MK();\n", "both", "[1]")
add("r7_exception_forms_counter_chain", "#define MK(p, q) __CO ## p ## UNT ## q ## ER__\nint x = MK(, );\n", "both", "[1]")
s = s[:end] + "\n" + "\n".join(new) + s[end:]
open(p, "w").write(s)
