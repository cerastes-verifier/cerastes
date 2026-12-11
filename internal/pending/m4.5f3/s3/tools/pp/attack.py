#!/usr/bin/env python3
# attack the preprocessor-channel scanner: each case is (name, text, modes, expected lines of preprocessor_state_change)
import subprocess, os, re, sys
ROOT = "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3"
D = ROOT + "/build/m4.5f3/s3/edg-backend-p/attack"
os.makedirs(D, exist_ok=True)
both = ("c23", "c++20")
cases = [
 ("line_comment", "// __COUNTER__\nint a;\n", both, []),
 ("block_comment_multi", "/* a\n __COUNTER__ \n */ int a;\n", both, []),
 ("string", 'const char* s = "__COUNTER__";\n', both, []),
 ("char_dq", "char c = '\"'; int x = __COUNTER__;\n", both, [1]),
 ("escaped_quote", 'const char* s = "a\\"__COUNTER__";\n', both, []),
 ("splice_ident", "int x = __COUN\\\nTER__;\n", both, [1]),
 ("splice_blank_ident", "int x = __COUN\\  \nTER__;\n", both, [1]),
 ("splice_in_line_comment", "// foo \\\n __COUNTER__\nint a;\n", both, []),
 ("splice_in_comment_start", "/\\\n* __COUNTER__ */ int a;\n", both, []),
 ("splice_in_string_end", 'const char* s = "abc\\\n__COUNTER__";\n', both, []),
 ("raw_string_cxx", 'const char* s = R"x(__COUNTER__ ")x";\n', ("c++20",), [1]),  # round 5: raw content is read as identifiers
 ("raw_string_fake_end", 'const char* s = R"x( )x\\\n" __COUNTER__ )x";\n', ("c++20",), []),  # (EDG errors first: it takes the splice inside the raw string; the scan never runs)
 ("raw_string_c_is_ident", 'const char* s = R"x( __COUNTER__ ")x";\n', ("c23",), []),
 ("has_include_header", "#if __has_include(<__COUNTER__.h>)\n#endif\n", both, []),
 ("ucn_edg_errors_first", "int x = __COUNTER\\u005f_;\n", both, []),
 ("ucn_declared", "int __COUNTER\\u005f_ = 5;\nint f(void){ return __COUNTER__; }\n", both, [1, 2]),
 ("splice_pragma", "_Pr\\\nagma(\"x\")\nint a;\n", both, [1]),
 ("system_concat_paste", "#include <stdio.h>\nint x = __CONCAT(__COUN, TER__);\n", both, [2]),
 ("stringify_is_token", "#define S(x) #x\nconst char* s = S(__COUNTER__);\n", both, [2]),
 ("raw_prefixes", 'auto a = u8R"x(__COUNTER__)x"; auto b = LR"(__COUNTER__)"; auto c = uR"(__COUNTER__)"; int z;\n', ("c++20",), [1]),  # round 5
 ("raw_then_counter", 'const char* a = R"(x)"; int b = __COUNTER__;\n', ("c++20",), [1]),
 ("raw_multiline_content", 'const char* a = R"(\n__COUNTER__\n)"; int b;\n', ("c++20",), [2]),  # round 5
 ("line_after_raw_multiline", 'const char* a = R"(\n\n)"; int b = __COUNTER__;\n', ("c++20",), [3]),
 ("ucn_basic_decl_ok", "int a;\n", both, []),
 ("cmdline_counter", "int x = CTR;\n", both, [1], ["-DCTR=__COUNTER__"]),
 ("cmdline_pragma", "int a;\nPUSH\nint b;\n", both, [2], ["-DPUSH=_Pragma(\"push_macro(\\\"N\\\")\")"]),
 ("cmdline_chain", "#define MINE CTR\nint x = 0;\n", both, [1], ["-DCTR=__COUNTER__"]),
 ("cmdline_unrelated", "int x = OK;\n", both, [], ["-DOK=1"]),
 ("abs_cdefs_walk_mode_refuses_the_header_itself", "#include \"/usr/include/x86_64-linux-gnu/sys/cdefs.h\"\n__glibc_macro_warning1(push_macro(\"N\"))\nint a;\n", both, [807]),
 ("regex_paste", "#include <regex.h>\nint x = __REPB_PREFIX(COUNTER__);\n", ("c23",), [2]),
 ("regex_pragma_unreached", "#include <regex.h>\nint x = 0;\n", ("c23",), []),
 ("link_elfw_pragma", "#include <link.h>\n_ElfW(,,Pragma)(\"push_macro(\\\"N\\\")\")\nint x;\n", ("c23",), [2]),
 ("bom_pragma", "\ufeff_Pragma(\"x\")\nint a;\n", both, [1]),
 ("bom_counter", "\ufeffint x = __COUNTER__;\n", both, [1]),
 ("bom_only", "\ufeffint x;\n", both, []),
 ("two_level_macro_piece", "#define A __COUN\n#define CAT(a,b) a##b\n#define XCAT(a,b) CAT(a,b)\nint x = XCAT(A, TER__);\n", both, [1]),
 ("digit_sep", "int a = 1'000; int b = __COUNTER__;\n", both, [1]),
 ("skipped_group_apostrophe", "#if 0\ndon't use __COUNTER__\n#endif\n", both, [2]),
 ("define_body", "#define N __COUNTER__\n", both, [1]),
 ("ifdef", "#ifdef __COUNTER__\n#endif\n", both, [1]),
 ("defined", "#if defined(__COUNTER__)\n#endif\n", both, [1]),
 ("paste_counter", "#define CAT(a,b) a##b\nint x = CAT(__COUN,TER__);\n", both, [2]),
 ("paste_pragma", "#define CAT(a,b) a##b\nCAT(_Pra,gma)(\"pack(push,1)\")\nint x;\n", both, [2]),
 ("paste_three", "#define CAT3(a,b,c) a##b##c\nint x = CAT3(__COU,NT,ER__);\n", both, [2]),
 ("tainted_system", "#include <stdio.h>\n__glibc_macro_warning1(push_macro(\"N\"))\nint x;\n", both, [2]),
 ("pragma_directive", "#define N 1\n#pragma push_macro(\"N\")\n#undef N\n#define N 2\n#pragma pop_macro(\"N\")\nint a = N;\n", both, []),
 ("substring_idents", "int my__COUNTER__x; int _Pragma2; int x_Pragma;\n", both, []),
 ("prefix_string", 'const char* a = u8"__COUNTER__"; int c = L\'x\';\n', both, []),
 ("crlf", "int x = __COUNTER__;\r\nint y;\r\n", both, [1]),
 ("crlf_splice", "int x = __COUN\\\r\nTER__;\r\n", both, [1]),
 ("comment_quote", "/* \" */ int x = __COUNTER__;\n", both, [1]),
 ("comment_apos", "/* ' */ int x = __COUNTER__;\n", both, [1]),
 ("string_slashes", 'const char* s = "//"; int x = __COUNTER__;\n', both, [1]),
 ("digraph_define", "%:define N __COUNTER__\n", both, [1]),
 ("hash_not_start", "int a; int b = 1 # __COUNTER__\n;\n", both, []),
 ("pragma_op_after_comment", "/* c */ _Pragma(\"once\")\nint a;\n", both, [1]),
 ("two_per_line", "int x = __COUNTER__ + __COUNTER__;\n", both, [1]),
 ("unterminated_string_resumes", "int a; /* unterminated: \"abc\n__COUNTER__ */ int b;\n", both, []),
 ("ident_after_string_prefix_noquote", "int u8x = __COUNTER__;\n", both, [1]),
 ("include_angle_then_counter", "#if __has_include(<stdio.h>) && __COUNTER__\n#endif\n", both, [1]),

 # ---- round 6: a character literal re-lexed after a pp-number, an empty middle operand (Audit G6) ----
 ("chr_counter_content", "int c = '__COUNTER__';\n", both, [1]),
 ("chr_harmless_ok", "char a = 'a'; char b = '\\n'; int c = '\\x41'; char d = '\\''; char e = '\"'; int z = 1'000;\n", both, []),
 ("chr_ucn_content", "int c = '\\u005fPragma';\n", both, [1]),
 ("chr_x01_empty_middle", '#define CAT3(a,b,c) a ## b ## c\n#define Q EAT(\n#define EAT(...)\n#define N 1\n#define F CAT3(0x1, , \'a _Pragma("push_macro(\\"N\\")") Q \\\'x\') )\nint a = (F);\n', both, [5]),
 ("chr_x02_checked_flag", '#define CAT(a,b) a ## b\n#define Q EAT(\n#define EAT(...)\n#define N 1\n#define F CAT(0x1, \'a _Pragma("push_macro(\\"N\\")") Q \\\'x\') )\nint a = (F);\n', both, [5], ["--diag_warning=1665"]),
 ("chr_counter_empty_middle", '#define CAT3(a,b,c) a ## b ## c\n#define Q EAT(\n#define EAT(...)\n#define F CAT3(0x1, , \'a + __COUNTER__ Q \\\'x\') )\nint a = (F);\n', both, [4]),
 ("chr_piece_pool", "#define CAT(a, b) a##b\nint CAT(__COUN, 1) = 0;\nint c = 'TER__';\n", both, [2]),
 ("empty_mid_harmless_ok", "#define CAT3(a,b,c) a ## b ## c\nint CAT3(v, , 1) = 1;\nint CAT3(w, 2, 3) = 1;\nchar d = CAT3('a', , );\n", both, []),
 ("empty_mid_ppnumber", "#define CAT3(a,b,c) a ## b ## c\n#define X1e 0\nint x = CAT3(X, , 1e+_Pragma)(\"x\") 0;\n", both, [3]),
 ("empty_mid_raw", '#define CAT3(a,b,c) a ## b ## c\n#define XR EAT(\n#define Q EAT(\n#define EAT(...)\n#define N 1\nint a = (0 CAT3(X, , R"x(") _Pragma("push_macro(\\"N\\")") ) Q ")x"));\n', ("c++20",), [6]),
 ("ud_suffix_pragma_refused_overrefuse", 'unsigned long operator""_Pragma(const char*, unsigned long);\nunsigned long a = "x"_Pragma;\n', ("c++20",), [1, 2]),
 ("ud_suffix_harmless_ok", 'unsigned long operator""_foo(const char*, unsigned long);\nunsigned long a = "x"_foo;\n', ("c++20",), []),
 ("string_content_ok", 'const char* s = "__COUNTER__ _Pragma";\n', both, []),

 # ---- round 5: a raw string literal is lexed again by a failed paste, and `## __VA_OPT__` is not checked by EDG (Audit G5) ----
 ("raw_counter_content", 'const char* s = R"x(__COUNTER__ ")x";\n', ("c++20",), [1]),
 ("raw_pragma_in_content_ok_text", 'const char* s = R"x(a b "quoted" ) text)x"; int z;\n', ("c++20",), []),
 ("raw_ucn_content", 'const char* s = R"x(\\u005fPragma)x";\n', ("c++20",), [1]),
 ("raw_delimiter_target", 'const char* s = R"_Pragma(x)_Pragma";\n', ("c++20",), [1]),
 ("raw_prefix_u8_content", 'auto s = u8R"(__COUNTER__)";\n', ("c++20",), [1]),
 ("raw_multiline_second_line", 'const char* a = R"(\nok\n __COUNTER__\n)"; int b;\n', ("c++20",), [3]),
 ("raw_piece_pool", '#define CAT(a, b) a##b\nint CAT(__COUN, 1) = 0;\nconst char* s = R"x(TER__)x";\n', ("c++20",), [2]),
 ("raw_splice_in_content", 'const char* s = R"x(__COU\\\nNTER__)x";\n', ("c++20",), [1]),
 ("raw_wrapped_paste_flag", '#define CAT(a, b) a##b\n#define XR EAT(\n#define Q EAT(\n#define EAT(...)\n#define N 1\n#define F(a) CAT(X, R"x(") _Pragma("push_macro(\\"N\\")") ) Q ")x")\nint f() { return N; }\n', ("c++20",), [6], ["--diag_warning=1665"]),
 ("vaopt_paste_own", '#define F(...) X ## __VA_OPT__(1)\nint X1;\n', ("c++20", "c23"), [1]),
 ("vaopt_paste_nospace", '#define F(...) X##__VA_OPT__(1)\nint X1;\n', ("c++20", "c23"), [1]),
 ("vaopt_paste_digraph", '#define F(...) X %:%: __VA_OPT__(1)\nint X1;\n', ("c++20", "c23"), [1]),
 ("vaopt_paste_comment", '#define F(...) X ## /* c */ __VA_OPT__(1)\nint X1;\n', ("c++20", "c23"), [1]),
 ("vaopt_paste_splice", '#define F(...) X ##\\\n __VA_OPT__(1)\nint X1;\n', ("c++20", "c23"), [2]),
 ("vaopt_paste_twice", '#define F(...) X ## ## __VA_OPT__(1)\nint X1;\n', ("c++20", "c23"), [1]),
 ("vaopt_in_skipped_group", '#if 0\n#define F(...) X ## __VA_OPT__(1)\n#endif\n', ("c++20", "c23"), [2]),
 ("vaopt_left_ok", '#define F(...) __VA_OPT__(a) ## b\nint ab;\n', ("c++20", "c23"), []),
 ("vaopt_plain_ok", '#define F(...) f(0 __VA_OPT__(,) __VA_ARGS__)\nint f(int, ...);\n', ("c++20", "c23"), []),
 ("vaopt_stringize_ok", '#define F(...) #__VA_OPT__(1)\nint a;\n', ("c++20",), []),
 ("gnu_comma_paste_ok", '#define E(fmt, ...) f(fmt, ## __VA_ARGS__)\nint f(const char*, ...);\nint g(void) { return E("a") + E("a", 1); }\n', ("c++20", "c23"), []),
 ("vaopt_paste_cmdline", 'int X1;\nvoid g(void) { F(1); }\n', ("c++20", "c23"), [2], ["-DF(...)=X##__VA_OPT__(1)"]),
 ("vaopt_paste_cmdline_unreached", 'int X1;\nint y = 0;\n', ("c++20", "c23"), [], ["-DF(...)=X##__VA_OPT__(1)"]),
 ("vaargs_paste_own", '#define F(...) X ## __VA_ARGS__\nint X1;\n', ("c++20", "c23"), [1]),
 ("vaargs_paste_named_variadic", '#define F(args...) X ## args\nint X1;\n', ("c++20", "c23"), [1]),
 ("vaargs_paste_named_variadic_second", '#define F(a, rest...) a ## rest\nint X1;\n', ("c++20", "c23"), [1]),
 ("vaargs_paste_left_param", '#define F(a, ...) a ## __VA_ARGS__\nint X1;\n', ("c++20", "c23"), [1]),
 ("vaargs_comma_gnu_ok", '#define E(fmt, ...) f(fmt, ## __VA_ARGS__)\nint f(const char*, ...);\n', ("c++20", "c23"), []),
 ("vaargs_comma_gnu_nospace_ok", '#define E(fmt, ...) f(fmt,##__VA_ARGS__)\nint f(const char*, ...);\n', ("c++20", "c23"), []),
 ("vaargs_comma_gnu_named_ok", '#define E(fmt, args...) f(fmt, ## args)\nint f(const char*, ...);\n', ("c++20", "c23"), []),
 ("vaargs_not_paste_ok", '#define E(fmt, ...) f(fmt, __VA_ARGS__) # __VA_ARGS__\nint f(const char*, ...);\n', ("c++20", "c23"), []),
 ("vaargs_left_ok", '#define E(...) __VA_ARGS__ ## 1\nint f(void);\n', ("c++20", "c23"), []),
 ("vaargs_paste_cmdline", 'int X1;\nvoid g(void) { F(1); }\n', ("c++20", "c23"), [2], ["-DF(...)=X##__VA_ARGS__"]),
 ("vaargs_paste_cmdline_named", 'int X1;\nvoid g(void) { F(1); }\n', ("c++20", "c23"), [2], ["-DF(args...)=X##args"]),
 ("vaargs_comma_cmdline_ok", 'int f(int, ...);\nvoid g(void) { f(F(1)); }\n', ("c++20", "c23"), [], ["-DF(a, ...)=a, ##__VA_ARGS__"]),
 ("vaopt_paste_system_unreached", '#include <stdio.h>\nint y = 0;\n', ("c++20", "c23"), []),
 ("prefix_piece_flag", '#define CAT(a, b) a##b\nint v = CAT(X, u8"a");\n', ("c++20", "c23"), [2], ["-DXu8=__COUNTER__+sizeof", "--diag_warning=1665"]),
 ("prefix_piece_L_flag", "#define CAT(a, b) a##b\nint v = CAT(X, L'a');\n", ("c++20", "c23"), [2], ["-DXL=__COUNTER__+sizeof", "--diag_warning=1665"]),

 # ---- round 4: an invalid paste (#1665: the front end lexes the joined text again) and numbers the front end makes (Audit G4) ----
 ("inv_pragma_flag", "#define CAT(a, b) a##b\n#define X1e 0\nint x = CAT(X, 1e+_Pragma)(\"x\") 0;\n", both, [3], ["--diag_warning=1665"]),
 ("inv_counter_flag", "#define CAT(a, b) a##b\n#define X1e 0\nint x = CAT(X, 1e+__COUNTER__);\n", both, [3], ["--diag_warning=1665"]),
 ("inv_dot_flag", "#define CAT(a, b) a##b\n#define X1 s\nstruct { int m; } s;\nint f(void) { int x = CAT(X, 1._Pragma)(\"x\") m; return x; }\n", both, [4], ["--diag_warning=1665"]),
 ("inv_piece_flag", "#define CAT(a, b) a##b\n#define XCAT(a, b) CAT(a, b)\n#define X1e 0\nint x = XCAT(CAT(X, 1e+__COUN), TER__);\n", both, [4], ["--diag_warning=1665"]),
 ("inv_number_ok", "int a = 1e+5; double b = 0x1.8p+3; double c = 1.5e-3; int d = 1'000;\n", both, []),
 ("inv_tainted_name_flag", "#include <sys/cdefs.h>\n#define CAT(a, b) a##b\n#define X1 s\nstruct { int m; } s;\nint f(void) { int y = CAT(X, 1.__glibc_macro_warning1)(push_macro(\"N\")) m; return y; }\n", both, [5], ["--diag_warning=1665"]),
 ("attr_number_cxx", "#define CAT(a, b) a##b\n#define XCAT(a, b) CAT(a, b)\nint v = 0 XCAT(X, __has_cpp_attribute(nodiscard))(x);\n", ("c++20",), [3], ["-DX201907L(m)=_Pragma(#m)"]),
 ("attr_number_c", "#define CAT(a, b) a##b\n#define XCAT(a, b) CAT(a, b)\nint v = 0 XCAT(X, __has_c_attribute(nodiscard))(x);\n", ("c23",), [3], ["-DX202003L(m)=_Pragma(#m)"]),
 ("number_with_suffix_ok", "#define CAT(a, b) a##b\nint CAT(v, 1L) = 1;\n", both, []),

 # ---- round 3: names formed by pasting (Audit G3 finding 1) ----
 ("name_paste_cdefs", "#include <sys/cdefs.h>\n#define CAT(a, b) a##b\nCAT(__glibc_macro_, warning1)(push_macro(\"N\"))\nint x;\n", both, [3]),
 ("name_paste_cdefs_digit", "#include <sys/cdefs.h>\n#define CAT(a, b) a##b\nCAT(__glibc_macro_warning, 1)(push_macro(\"N\"))\nint x;\n", both, [3]),
 ("name_paste_cdefs_line", "#include <sys/cdefs.h>\n#define CAT2(a, b) a##b\n#define CAT(a, b) CAT2(a, b)\n#line 1\nCAT(__glibc_macro_warning, __LINE__)(push_macro(\"N\"))\nint x;\n", both, [5]),
 ("name_paste_cdefs_xcat", "#include <sys/cdefs.h>\n#define CAT(a, b) a##b\n#define XCAT(a, b) CAT(a, b)\nXCAT(__glibc_macro_, warning1)(push_macro(\"N\"))\nint x;\n", both, [4]),
 ("name_paste_cdefs_three", "#include <sys/cdefs.h>\n#define CAT3(a, b, c) a##b##c\nCAT3(__glibc, _macro_, warning1)(push_macro(\"N\"))\nint x;\n", both, [3]),
 ("name_paste_cdefs_concat", "#include <sys/cdefs.h>\n__CONCAT(__glibc_macro_, warning1)(push_macro(\"N\"))\nint x;\n", both, [2]),
 ("name_paste_cmdline", "#define CAT(a, b) a##b\nint x = CAT(XY, ZW);\n", both, [2], ["-DXYZW=__COUNTER__"]),
 ("name_paste_cmdline_chain", "#define CAT(a, b) a##b\nint x = CAT(XY, ZW);\n", both, [2], ["-DXYZW=AB", "-DAB=__COUNTER__"]),
 ("name_paste_cmdline_pieces_from_macros", "#define CAT(a, b) a##b\n#define XCAT(a, b) CAT(a, b)\nint x = XCAT(PFX, SFX);\n", both, [3], ["-DPFX=XY", "-DSFX=ZW", "-DXYZW=__COUNTER__"]),
 ("name_paste_cmdline_unrelated", "#define CAT(a, b) a##b\nint x = CAT(XY, ZW);\n", both, [], ["-DXYZW=1"]),
 ("name_paste_regex", "#include <regex.h>\n#define CAT(a, b) a##b\nint x = CAT(__REPB_, PREFIX)(COUNTER__);\n", ("c23",), [3]),
 ("name_paste_own_only_exempt", "#define XYZW __COUNTER__\n#define CAT(a, b) a##b\nint x = CAT(XY, ZW);\n", both, [1]),
 ("name_paste_nontarget_ok", "#include <stdio.h>\n#include <sys/cdefs.h>\n#define CAT(a, b) a##b\nint CAT(my, var) = 1;\nint main(void) { return CAT(my, var) - 1; }\n", both, []),
 ("name_paste_va_opt", "#include <sys/cdefs.h>\n#define G(...) __glibc_macro_ ## __VA_OPT__(warning1)\nG(1)(push_macro(\"N\"))\nint x;\n", both, [2]),
 ("name_paste_libcxx_push", "#include <cstddef>\n#define CAT(a, b) a##b\nCAT(_LIBCPP_PUSH_, MACROS)\nint x;\n", ("c++20",), [3]),
 ("name_paste_pstl", "#include <cstddef>\n#define CAT(a, b) a##b\nCAT(_PSTL_, PRAGMA)(push_macro(\"N\"))\nint x;\n", ("c++20",), [3]),
]
bad = 0
for case in cases:
    name, text, modes, want = case[:4]
    extra = list(case[4]) if len(case) > 4 else []
    for m in modes:
        ext = ".c" if m == "c23" else ".cpp"
        f = f"{D}/{name}_{m}{ext}"
        open(f, "wb").write(text.encode())
        r = subprocess.run([ROOT + "/scripts/cerastes-fe.sh", "--" + m, "--display_error_number", "--no_wrap_diagnostics"] + extra + [f], capture_output=True, text=True, cwd=ROOT)
        out = r.stdout + r.stderr
        got = sorted(set(int(x) for x in re.findall(r'line (\d+): error\s+#cerastes-preprocessor_state_change', out)))
        incomplete = "preprocessor_scan_incomplete" in out
        ok = got == want and not incomplete
        if not ok:
            bad += 1
        print(("ok   " if ok else "FAIL ") + f"{name} {m}: got {got} want {want}" + (" INCOMPLETE" if incomplete else ""))
print("failures:", bad)
sys.exit(1 if bad else 0)
