#!/usr/bin/env python3
"""Writes the drafts of S18 H1 (tests/annotations/...) and the `b` files of the pairs.

One entry per form.  `// <- here` marks a line that the test expects a report at;
the expect lines are computed from the marks, never typed.
"""
import os
import shutil

ROOT = os.path.dirname(os.path.abspath(__file__))
DRAFT = os.path.join(ROOT, "drafts", "tests", "annotations")
PAIRS = os.path.join(ROOT, "pairs")
BOTH = "c23, c++20"
MARK = "// <- here"
TAG = "cerastes-unsupported_annotation"

# name -> (guard handled by the text itself)
HEADERS = {}
NEG = []   # dicts
POS = []
TWINS = []


def header(name, body, guard=True):
    if guard:
        g = name.upper().replace(".", "_")
        body = f"#ifndef {g}\n#define {g}\n{body}#endif\n"
    HEADERS[name] = body


def neg(name, ext, pins, a, b=None, mode=None, c_only=None, twin=None, options=None, b_name=None, errors=None,
        note=None):
    NEG.append(dict(name=name, ext=ext, pins=pins, a=a, b=b, mode=mode, c_only=c_only, twin=twin, options=options,
                    errors=errors, note=note))


def pos(name, ext, pins, src, mode=None, c_only=None):
    POS.append(dict(name=name, ext=ext, pins=pins, src=src, mode=mode, c_only=c_only))


def twin(name, ext, pins, src, of, category, mode=None, c_only=None):
    TWINS.append(dict(name=name, ext=ext, pins=pins, src=src, of=of, category=category, mode=mode, c_only=c_only))


ATTR = "#include <cerastes.h>\n"


def impl(value, check=None, pre=""):
    """cap() returns value and main checks it."""
    check = value if check is None else check
    return (f"{pre}int cap(void)\n{{\n  return {value};\n}}\n\n"
            f"int main(void)\n{{\n  [[maybe_unused]] int v = cap();\n  CERASTES_CHECK(v == {check});\n  return 0;\n}}\n")


def inc(h):
    return f'#include "../headers/{h}"\n'


# ---------------------------------------------------------------- 1. a macro value
header("own_text_value.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == N);\n")
neg("own_text_define_contract", "c",
    "a `#define` above the include that the header's contract names: the header would mean another value in another file",
    a=f"#define N 3  {MARK}\n" + inc("own_text_value.h") + "\n" + impl(3),
    b="#define N 4\n" + inc("own_text_value.h") + "\n" + impl(4))

header("own_text_enum.h", ATTR + "\nenum { OWN_TEXT_CAP = N };\n\nint cap(void)\n    CERASTES_ENSURES(r, r == OWN_TEXT_CAP);\n")
neg("own_text_define_enumerator", "c",
    "a `#define` that gives the header's enumerator, which the header's contract names, its value",
    a=f"#define N 3  {MARK}\n" + inc("own_text_enum.h") + "\n" + impl(3),
    b="#define N 4\n" + inc("own_text_enum.h") + "\n" + impl(4))

header("own_text_bound.h", ATTR + "\ntypedef int own_text_row[N];\n\nint cap(void)\n"
       "    CERASTES_ENSURES(r, r == (int)(sizeof(own_text_row) / sizeof(int)));\n")
neg("own_text_define_bound", "c",
    "a `#define` that gives the bound of a header's array type, which the header's contract measures, its value",
    a=f"#define N 3  {MARK}\n" + inc("own_text_bound.h") + "\n" + impl(3),
    b="#define N 4\n" + inc("own_text_bound.h") + "\n" + impl(4))

header("own_text_if.h", ATTR + "\n#if N == 3\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n#else\nint cap(void)\n"
       "    CERASTES_ENSURES(r, r == 4);\n#endif\n")
neg("own_text_define_in_if", "c",
    "a `#define` that selects a header's contract through `#if`",
    a=f"#define N 3  {MARK}\n" + inc("own_text_if.h") + "\n" + impl(3),
    b="#define N 4\n" + inc("own_text_if.h") + "\n" + impl(4))

header("own_text_ifdef.h", ATTR + "\n#ifdef N\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n#else\nint cap(void)\n"
       "    CERASTES_ENSURES(r, r == 4);\n#endif\n")
neg("own_text_define_in_ifdef", "c",
    "a `#define` that selects a header's contract through `#ifdef`, which leaves no macro record",
    a=f"#define N  {MARK}\n" + inc("own_text_ifdef.h") + "\n" + impl(3),
    b=inc("own_text_ifdef.h") + "\n" + impl(4))

header("own_text_has_n.h", "#define OWN_TEXT_HAS_N defined(N)\n")
header("own_text_has_n_contract.h", ATTR + "\n#if OWN_TEXT_HAS_N\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n#else\n"
       "int cap(void)\n    CERASTES_ENSURES(r, r == 4);\n#endif\n")
neg("own_text_define_in_defined_macro", "c",
    "a `#define` that a `defined` held in another header's macro body tests, in a second header: no token of `N` stands where it is tested",
    a=f"#define N  {MARK}\n" + inc("own_text_has_n.h") + inc("own_text_has_n_contract.h") + "\n" + impl(3),
    b=inc("own_text_has_n.h") + inc("own_text_has_n_contract.h") + "\n" + impl(4))

header("own_text_paste.h", ATTR + "#define OWN_TEXT_CAT(a, b) a##b\n\nint cap(void)\n    CERASTES_ENSURES(r, r == OWN_TEXT_CAT(LIM, IT));\n")
neg("own_text_define_pasted", "c",
    "a `#define` whose name no header spells: a header pastes it together in its contract, so only the macro record shows it",
    a=f"#define LIMIT 3  {MARK}\n" + inc("own_text_paste.h") + "\n" + impl(3),
    b="#define LIMIT 4\n" + inc("own_text_paste.h") + "\n" + impl(4))

header("own_text_paste_enum.h", ATTR + "#define OWN_TEXT_CAT2(a, b) a##b\n\nenum { OWN_TEXT_PASTED = OWN_TEXT_CAT2(LIM, IT) };\n\n"
       "int cap(void)\n    CERASTES_ENSURES(r, r == OWN_TEXT_PASTED);\n")
neg("own_text_define_pasted_enumerator", "c",
    "a `#define` whose name no header spells: a header pastes it together in an enumerator that its contract names",
    a=f"#define LIMIT 3  {MARK}\n" + inc("own_text_paste_enum.h") + "\n" + impl(3),
    b="#define LIMIT 4\n" + inc("own_text_paste_enum.h") + "\n" + impl(4))

header("own_text_erase.h", ATTR + "\n#ifndef OWN_TEXT_CONTRACT\n#define OWN_TEXT_CONTRACT(c) c\n#endif\n\n"
       "int cap(void)\n    OWN_TEXT_CONTRACT(CERASTES_ENSURES(r, r == 3));\n")
neg("own_text_define_erasing", "c",
    "a `#define` of an erasing macro around the header's only contract: the header then has none in this file",
    a=f"#define OWN_TEXT_CONTRACT(c)  {MARK}\n" + inc("own_text_erase.h") + "\n" +
      "int cap(void)\n{\n  return 4;\n}\n",
    b=inc("own_text_erase.h") + "\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n  CERASTES_CHECK(v == 3);\n  return 0;\n}\n")

header("own_text_fnlike.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == OWN_TEXT_LIM(0));\n")
neg("own_text_define_function_like", "c",
    "a function-like `#define` above the include that the header's contract invokes",
    a=f"#define OWN_TEXT_LIM(x) 3  {MARK}\n" + inc("own_text_fnlike.h") + "\n" + impl(3),
    b="#define OWN_TEXT_LIM(x) 4\n" + inc("own_text_fnlike.h") + "\n" + impl(4))

# ---------------------------------------------------------------- 2. the contract removed
header("own_text_quiet.h", ATTR + "\nint cap(void)\n#ifndef QUIET\n    CERASTES_ENSURES(r, r == 3)\n#endif\n    ;\n")
neg("own_text_define_quiet", "c",
    "a `#define` that removes a header's only contract through `#ifndef`: this file verifies a body that another file's caller does not get",
    a=f"#define QUIET  {MARK}\n" + inc("own_text_quiet.h") + "\n" + "int cap(void)\n{\n  return 4;\n}\n",
    b=inc("own_text_quiet.h") + "\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n  CERASTES_CHECK(v == 3);\n  return 0;\n}\n")

header("own_text_guarded.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n", guard=True)
neg("own_text_define_guard", "c",
    "a `#define` of the header's include guard: the whole header, its contract included, is skipped",
    a=f"#define OWN_TEXT_GUARDED_H  {MARK}\n" + inc("own_text_guarded.h") + "\n" + "int cap(void)\n{\n  return 4;\n}\n",
    b=inc("own_text_guarded.h") + "\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n  CERASTES_CHECK(v == 3);\n  return 0;\n}\n")

# ---------------------------------------------------------------- 3. undef, push_macro, pop_macro
header("own_text_limit.h", "enum { LIMIT = 4 };\n#define LIMIT 3\n")
header("own_text_limit_contract.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == LIMIT);\n")
neg("own_text_undef_hides_enumerator", "c",
    "an `#undef` of a header's macro that hides a header's enumerator: the second header's contract then reads the enumerator",
    a=inc("own_text_limit.h") + f"#undef LIMIT  {MARK}\n" + inc("own_text_limit_contract.h") + "\n" + impl(4),
    b=inc("own_text_limit.h") + inc("own_text_limit_contract.h") + "\n" + impl(3))

header("own_text_push_base.h", "#define N 3\n")
header("own_text_push_pop.h", ATTR + '#undef N\n#define N 4\n#pragma pop_macro("N")\n\nint cap(void)\n    CERASTES_ENSURES(r, r == N);\n')
neg("own_text_push_macro", "c",
    "a `#pragma push_macro` that a second header pops: the pop gives the macro the value this file saved",
    a=inc("own_text_push_base.h") + f'#pragma push_macro("N")  {MARK}\n' + inc("own_text_push_pop.h") + "\n" + impl(3),
    b=inc("own_text_push_base.h") + inc("own_text_push_pop.h") + "\n" + impl(4))

header("own_text_pop_base.h", '#define N 3\n#pragma push_macro("N")\n#undef N\n#define N 4\n')
header("own_text_pop_contract.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == N);\n")
neg("own_text_pop_macro", "c",
    "a `#pragma pop_macro` in the file that restores a value a header had saved: the second header's contract reads it",
    a=inc("own_text_pop_base.h") + f'#pragma pop_macro("N")  {MARK}\n' + inc("own_text_pop_contract.h") + "\n" + impl(3),
    b=inc("own_text_pop_base.h") + inc("own_text_pop_contract.h") + "\n" + impl(4))

# ---------------------------------------------------------------- 4. own declarations
header("own_text_size.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == (int)sizeof(T));\n")
neg("own_text_typedef", "c",
    "a typedef above the include that the header's contract measures",
    a=f"typedef int T;  {MARK}\n" + inc("own_text_size.h") + "\n" + impl(4),
    b="typedef long T;\n" + inc("own_text_size.h") + "\n" + impl(8))

header("own_text_struct.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == (int)sizeof(struct s));\n")
neg("own_text_struct", "c",
    "a structure defined above the include that the header's contract measures",
    a=f"struct s {{ int a; }};  {MARK}\n" + inc("own_text_struct.h") + "\n" + impl(4),
    b="struct s { int a; int b; };\n" + inc("own_text_struct.h") + "\n" + impl(8))

header("own_text_constexpr.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == N);\n")
neg("own_text_inline_constexpr", "cpp",
    "a C++ `inline constexpr` variable above the include that the header's contract names: it has external linkage, so question 841's rule passes it",
    a=f"inline constexpr int N = 3;  {MARK}\n" + inc("own_text_constexpr.h") + "\n" + impl(3),
    b="inline constexpr int N = 4;\n" + inc("own_text_constexpr.h") + "\n" + impl(4))

header("own_text_versions.h", "namespace v1 {\ninline constexpr int lim = 3;\n}\nnamespace v2 {\ninline constexpr int lim = 4;\n}\n")
header("own_text_lim_contract.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == lim);\n")
neg("own_text_using_directive", "cpp",
    "a using-directive above the include: the header's unqualified name is found through it",
    a=inc("own_text_versions.h") + f"using namespace v1;  {MARK}\n" + inc("own_text_lim_contract.h") + "\n" + impl(3),
    b=inc("own_text_versions.h") + "using namespace v2;\n" + inc("own_text_lim_contract.h") + "\n" + impl(4))

neg("own_text_using_declaration", "cpp",
    "a using-declaration above the include: the header's unqualified name is found through it",
    a=inc("own_text_versions.h") + f"using v1::lim;  {MARK}\n" + inc("own_text_lim_contract.h") + "\n" + impl(3),
    b=inc("own_text_versions.h") + "using v2::lim;\n" + inc("own_text_lim_contract.h") + "\n" + impl(4))

header("own_text_cfg_contract.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == cfg::lim);\n")
neg("own_text_namespace_alias", "cpp",
    "a namespace alias above the include that the header's qualified name goes through",
    a=inc("own_text_versions.h") + f"namespace cfg = v1;  {MARK}\n" + inc("own_text_cfg_contract.h") + "\n" + impl(3),
    b=inc("own_text_versions.h") + "namespace cfg = v2;\n" + inc("own_text_cfg_contract.h") + "\n" + impl(4))

header("own_text_traits.h", "namespace v1 {\nenum kinds : int { lim_ = 3 };\n}\nnamespace v2 {\nenum kinds : int { lim_ = 4 };\n}\n")
header("own_text_kind_contract.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == (int)cfg::lim_);\n")
neg("own_text_type_alias_qualifier", "cpp",
    "a type alias above the include that the header's qualified name goes through: the IL drops the qualifier",
    a=inc("own_text_traits.h") + f"using cfg = v1::kinds;  {MARK}\n" + inc("own_text_kind_contract.h") + "\n" + impl(3),
    b=inc("own_text_traits.h") + "using cfg = v2::kinds;\n" + inc("own_text_kind_contract.h") + "\n" + impl(4))

header("own_text_lib.h", "namespace lib {\nnamespace v1 {\ninline constexpr int lim = 3;\n}\nnamespace v2 {\n"
       "inline constexpr int lim = 4;\n}\n}\n")
header("own_text_lib_contract.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == lib::lim);\n")
neg("own_text_inline_namespace", "cpp",
    "an `inline namespace` declared empty above the include decides which member the header's qualified name finds",
    a=f"namespace lib {{ inline namespace v1 {{}} }}  {MARK}\n" + inc("own_text_lib.h") + inc("own_text_lib_contract.h") + "\n" + impl(3),
    b="namespace lib { inline namespace v2 {} }\n" + inc("own_text_lib.h") + inc("own_text_lib_contract.h") + "\n" + impl(4))

# ---------------------------------------------------------------- 5. wrapped includes
header("own_text_wrap_contract.h", 'extern "C" int cap(void)\n    CERASTES_ENSURES(r, r == lim);\n')
neg("own_text_include_in_namespace", "cpp",
    "an include wrapped in a namespace: the header's unqualified name is found inside it",
    a=ATTR + inc("own_text_versions.h") + f"namespace v1 {{  {MARK}\n" + inc("own_text_wrap_contract.h") + "}\n\n"
      'extern "C" int cap(void)\n{\n  return 3;\n}\n\nint main()\n{\n  [[maybe_unused]] int v = v1::cap();\n  CERASTES_CHECK(v == 3);\n  return 0;\n}\n',
    b=ATTR + inc("own_text_versions.h") + "namespace v2 {\n" + inc("own_text_wrap_contract.h") + "}\n\n"
      'extern "C" int cap(void)\n{\n  return 4;\n}\n\nint main()\n{\n  [[maybe_unused]] int v = v2::cap();\n  CERASTES_CHECK(v == 4);\n  return 0;\n}\n')

header("own_text_plain_contract.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n")
neg("own_text_include_in_extern_c", "cpp",
    "an include wrapped in `extern \"C\" {`",
    a=ATTR + f'extern "C" {{  {MARK}\n' + inc("own_text_plain_contract.h") + "}\n\n" + impl(3),
    b=ATTR + inc("own_text_plain_contract.h") + "\n" + impl(3))

header("own_text_body.h", "#define OWN_TEXT_BODY_CAP 3\n")
neg("own_text_include_in_function", "cpp",
    "a header included in a function body: a body opened around an include (a contract there is refused already)",
    a=f"int main()  {MARK}\n{{\n" + inc("own_text_body.h") + "  return OWN_TEXT_BODY_CAP - 3;\n}\n")

header("own_text_between.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == (int)sizeof(T));\n")
neg("own_text_between_includes", "c",
    "a declaration between two includes of user headers, which the second header's contract measures",
    a=inc("own_text_push_base.h") + f"typedef int T;  {MARK}\n" + inc("own_text_between.h") + "\n" + impl(4),
    b=inc("own_text_push_base.h") + "typedef long T;\n" + inc("own_text_between.h") + "\n" + impl(8))

# ---------------------------------------------------------------- 6. refused though no hole (1717, 1720)
HEADERS["own_text_colors.def"] = "X(OWN_TEXT_RED)\nX(OWN_TEXT_GREEN)\n"
neg("own_text_x_macro", "c",
    "an X-macro list configured above the include of the list: refused though the file itself reads the list (1717)",
    a=f"#define X(a) a,  {MARK}\n" + f"enum color {{  {MARK}\n" + inc("own_text_colors.def") + "#undef X\n};\n\n"
      "int main(void)\n{\n  return (int)OWN_TEXT_RED;\n}\n")

HEADERS["own_text_table.inc"] = "1, 2, 3\n"
neg("own_text_data_include", "c",
    "a data file included in the middle of an initializer: refused though no contract depends on it (1720)",
    a=f"static const int t[] = {{  {MARK}\n" + inc("own_text_table.inc") + "};\n\n"
      "int main(void)\n{\n  return t[0] - 1;\n}\n")

# ---------------------------------------------------------------- 7. a system header's test (1721)
header("own_text_path_max.h", ATTR + "#include <limits.h>\n\n#ifndef PATH_MAX\n#define PATH_MAX 1024\n#endif\n\n"
       "int cap(void)\n    CERASTES_ENSURES(r, r == PATH_MAX);\n")
neg("own_text_gnu_source", "c",
    "a feature-test macro above the include: a system header defines another value under it, and the user header's `#ifndef` keeps it (1721)",
    c_only="strict C23 hides PATH_MAX without _GNU_SOURCE, and C++ always defines it", mode="c23",
    a=f"#define _GNU_SOURCE  {MARK}\n" + inc("own_text_path_max.h") + "\n" + impl(4096),
    b=inc("own_text_path_max.h") + "\n" + impl(1024))

# ---------------------------------------------------------------- 8. -D whose replacement holds defined
header("own_text_command.h", ATTR + "\n#if H\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n#else\nint cap(void)\n"
       "    CERASTES_ENSURES(r, r == 4);\n#endif\n")
neg("own_text_command_line_defined", "c",
    "a `#define` that a command-line macro's `defined(N)` tests: `N` is in no header's text",
    options="'-DH=defined(N)'",
    a=f"#define N  {MARK}\n" + inc("own_text_command.h") + "\n" + impl(3),
    b=inc("own_text_command.h") + "\n" + impl(4))

# ---------------------------------------------------------------- 9. a header that ends inside its contract
header("own_text_open.h", ATTR + "int cap(void) [[cerastes::ensures(r, r ==\n", guard=False)
neg("own_text_header_ends_inside", "c",
    "a header that ends inside its contract, finished below the include: the value is this file's",
    a=inc("own_text_open.h").rstrip("\n") + f"  {MARK}\n3)]];\n\n" + impl(3),
    b=inc("own_text_open.h") + "4)]];\n\n" + impl(4))

header("own_text_open_skipped.h", ATTR + "int cap(void) [[cerastes::ensures(r, r ==\n#if 0\n3)]];\n#endif\n", guard=False)
neg("own_text_header_ends_inside_skipped", "c",
    "a header whose brackets balance in its raw text only through a skipped group",
    a=inc("own_text_open_skipped.h").rstrip("\n") + f"  {MARK}\n3)]];\n\n" + impl(3),
    b=inc("own_text_open_skipped.h") + "4)]];\n\n" + impl(4))

header("own_text_open_constant.h", ATTR + "static const int own_text_n;\nint cap(void)\n    CERASTES_ENSURES(r, r == own_text_n);\n"
       "static const int own_text_n =\n")
neg("own_text_header_ends_inside_initializer", "c",
    "a header that ends before the value of a constant its contract names, the value written below the include",
    c_only="C's tentative definition: C++ has no declaration of a const without a value", mode="c23",
    a=inc("own_text_open_constant.h").rstrip("\n") + f"  {MARK}\n3;\n\n" + impl(3),
    b=inc("own_text_open_constant.h") + "4;\n\n" + impl(4))

# ---------------------------------------------------------------- 10. the primary file again
header("own_text_self.h", ATTR + '\n#include "../negative/own_text_self.c"\n\nint cap(void)\n    CERASTES_ENSURES(r, r == N);\n\n'
       "#define OWN_TEXT_SELF_DONE 1\n")
neg("own_text_self", "c",
    "a header that includes the primary file again: the file's `#define` is read above the header's contract",
    a=inc("own_text_self.h").rstrip("\n") + f"  {MARK}\n#define N 3\n\n#ifdef OWN_TEXT_SELF_DONE\n" + impl(3) + "#endif\n",
    b=inc("own_text_self.h") + "#define N 4\n\n#ifdef OWN_TEXT_SELF_DONE\n" + impl(4) + "#endif\n")

# ---------------------------------------------------------------- 11. a macro invocation over a file's end
header("own_text_open_macro.h", ATTR + "int cap(void)\n    CERASTES_ENSURES(r, r ==\n", guard=False)
neg("own_text_macro_over_end", "c",
    "a header that ends inside a contract macro's arguments, finished below the include",
    a=inc("own_text_open_macro.h").rstrip("\n") + f"  {MARK}\n3);\n\n" + impl(3),
    b=inc("own_text_open_macro.h") + "4);\n\n" + impl(4))

header("own_text_open_first.h", ATTR + "int cap(void)\n    CERASTES_ENSURES(r, r ==\n", guard=False)
header("own_text_close_second.h", ");\n")
neg("own_text_macro_over_two_headers", "c",
    "a header ends inside a contract macro's arguments and a second header closes them, the value written between the includes",
    a=inc("own_text_open_first.h").rstrip("\n") + f"  {MARK}\n3\n" + inc("own_text_close_second.h") + "\n" + impl(3),
    b=inc("own_text_open_first.h") + "4\n" + inc("own_text_close_second.h") + "\n" + impl(4))

header("own_text_no_semicolon.h", ATTR + "\nint cap(void)\n")
neg("own_text_header_ends_without_semicolon", "c",
    "a header that ends in a declaration without `;`: the contract is written below the include",
    a=inc("own_text_no_semicolon.h").rstrip("\n") + f"  {MARK}\n    CERASTES_ENSURES(r, r == 3);\n\n" + impl(3),
    b=inc("own_text_no_semicolon.h") + "    CERASTES_ENSURES(r, r == 4);\n\n" + impl(4))

# ---------------------------------------------------------------- 12. an invocation of the .c file around an include
header("own_text_dropped.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n")
neg("own_text_invocation_around_include", "c",
    "an invocation of this file's macro around an include: the header's contract is its argument and vanishes",
    a=ATTR + "#define OWN_TEXT_DROP(...)\n" + f"OWN_TEXT_DROP(  {MARK}\n" + inc("own_text_dropped.h") + ")\n\n" +
      "int cap(void)\n{\n  return 4;\n}\n",
    b=ATTR + inc("own_text_dropped.h") + "\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n  CERASTES_CHECK(v == 3);\n  return 0;\n}\n")

# ---------------------------------------------------------------- 13. the primary file includes itself
neg("own_text_self_include", "c",
    "the primary file includes itself: it is read once",
    a=f"#ifndef OWN_TEXT_ONCE\n#define OWN_TEXT_ONCE\n#include <cerastes.h>\n#include \"../headers/own_text_plain_contract.h\"\n#include \"own_text_self_include.c\"  {MARK}\n"
      "int cap(void)\n    CERASTES_ENSURES(r, r == 3)\n{\n  return 3;\n}\n#endif\n")

# ---------------------------------------------------------------- 14. builtins that name the including file
header("own_text_level.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == __INCLUDE_LEVEL__);\n")
header("own_text_level_wrapper.h", '#include "own_text_level.h"\n')
neg("own_text_include_level", "c",
    "`__INCLUDE_LEVEL__` in a header's contract names how deep this file includes it",
    a=inc("own_text_level.h").rstrip("\n") + f"  {MARK}\n\n" + impl(1),
    b=inc("own_text_level_wrapper.h") + "\n" + impl(2))

header("own_text_level_body.h", ATTR + "\n#define OWN_TEXT_DEPTH __INCLUDE_LEVEL__\n\nint cap(void)\n"
       "    CERASTES_ENSURES(r, r == OWN_TEXT_DEPTH);\n")
neg("own_text_include_level_in_define", "c",
    "`__INCLUDE_LEVEL__` in the body of a header's `#define` that its contract invokes",
    a=inc("own_text_level_body.h").rstrip("\n") + f"  {MARK}\n\n" + impl(1))

header("own_text_base_file.h", ATTR + "\n#define OWN_TEXT_BASE __BASE_FILE__\n\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n")
neg("own_text_base_file", "c",
    "`__BASE_FILE__` in the body of a header's `#define`, used or not: it names this file",
    a=inc("own_text_base_file.h").rstrip("\n") + f"  {MARK}\n\n" + impl(3))

# ---------------------------------------------------------------- 15. a name that a system header holds as a parameter
neg("own_text_system_parameter_name", "c",
    "a `#define N` above a user include in a file that includes <string.h>, whose `memchr` macro has a parameter `N`: refused, though harmless",
    mode="c23", c_only="which names a system header holds differ in C++, where more are held",
    a="#include <string.h>\n" + f"#define N 16  {MARK}\n" + inc("own_text_guarded.h") + "\n" + impl(3))

# ---------------------------------------------------------------- 16. a header that ends in a `}` the .c file continues
header("own_text_open_brace.h", ATTR + "static const int own_text_brace;\nint cap(void)\n    CERASTES_ENSURES(r, r == own_text_brace);\n"
       "static const int own_text_brace = sizeof (char){ 0 }\n")
neg("own_text_header_ends_in_brace", "c",
    "a header whose last token is the `}` of a compound literal, the expression finished below the include: a `}` alone ends nothing",
    c_only="a compound literal", mode="c23",
    a=inc("own_text_open_brace.h").rstrip("\n") + f"  {MARK}\n + 2;\n\n" + impl(3),
    b=inc("own_text_open_brace.h") + " + 3;\n\n" + impl(4))

# ---------------------------------------------------------------- 17. a header that ends inside a digraph's braces
header("own_text_digraph.h", ATTR + "struct s;\n\nvoid put(struct s *p)\n    CERASTES_REQUIRES(cerastes_owns_block(p));\n\nstruct s <% int a;\n")
neg("own_text_header_ends_in_digraph", "c",
    "a header that ends inside `<%`, the structure finished below the include with another member",
    a="#include <stdlib.h>\n" + inc("own_text_digraph.h").rstrip("\n") + f"  {MARK}\nint b; %>;\n\n"
      "void put(struct s *p)\n{\n  p->a = 1;\n  p->b = 1;\n  free(p);\n}\n",
    b="#include <stdlib.h>\n" + inc("own_text_digraph.h") + "%>;\n\nint main(void)\n{\n"
      "  struct s *p = (struct s *)malloc(sizeof(struct s));\n  if (p != NULL)\n  {\n    p->a = 0;\n    put(p);\n  }\n  return 0;\n}\n")

# ---------------------------------------------------------------- 18. a header opened by `#include_next`
neg("own_text_include_next", "c",
    "a header opened by `#include_next`: the last include must be an `#include` (and the `#define` above it is refused)",
    a=f"#define N 3  {MARK}\n" + inc("own_text_value.h").replace("#include", "#include_next").rstrip("\n") + f"  {MARK}\n\n" + impl(3),
    b="#define N 4\n" + inc("own_text_value.h").replace("#include", "#include_next") + "\n" + impl(4))

# ---------------------------------------------------------------- 19. other spellings of `#include`
neg("own_text_digraph_include", "c",
    "a `%:include` as the last opener: the `#define` above it is refused as above a `#include`",
    a=f"#define N 3  {MARK}\n" + inc("own_text_value.h").replace("#include", "%:include") + "\n" + impl(3),
    b="#define N 4\n" + inc("own_text_value.h").replace("#include", "%:include") + "\n" + impl(4))

neg("own_text_computed_include", "c",
    "a computed `#include` as the last opener: the `#define` above it is refused as above a written one",
    a=f'#define N 3  {MARK}\n#define OWN_TEXT_HEADER "../headers/own_text_value.h"\n#include OWN_TEXT_HEADER\n\n' + impl(3),
    b='#define N 4\n#define OWN_TEXT_HEADER "../headers/own_text_value.h"\n#include OWN_TEXT_HEADER\n\n' + impl(4))

# 20 (`__has_warning(`, `__has_cpp_attribute(` over an include): no test.  The base refuses both as a configuration
# macro read (record 0011 item 4), and items 25 to 27 report only in a run with no other report.

# ---------------------------------------------------------------- a skipped group
header("own_text_skipped_name.h", ATTR + "\n#if 0\nint own_text_unused = OWN_TEXT_SKIPPED;\n#endif\n\n"
       "int cap(void)\n    CERASTES_ENSURES(r, r == 3);\n")
neg("own_text_name_in_skipped_group", "c",
    "a `#define` above the include whose name stands in a header only in a skipped group: the rule reads skipped groups too",
    a=f"#define OWN_TEXT_SKIPPED 3  {MARK}\n" + inc("own_text_skipped_name.h") + "\n" + impl(3))

# ---------------------------------------------------------------- 20. a literal that hides a comment's opener (Audit H, B1)
# The front end reads one literal; a scan that reads it otherwise takes the `/*` in it for a comment and stretches the
# directive's lines over the text below.
def hidden(before, define, at_include=False):
    drop = "OWN_TEXT_DROP(\n" if at_include or MARK in define else f"OWN_TEXT_DROP(  {MARK}\n"
    dropped = inc("own_text_dropped.h")
    if at_include:
        dropped = dropped.rstrip("\n") + f"  {MARK}\n"
    return (ATTR + "#define OWN_TEXT_DROP(...)\n" + define + drop + dropped +
            ") // */\n" + inc("own_text_only_defines.h") + "\nint cap(void)\n{\n  return 4;\n}\n")


def hidden_b():
    return (ATTR + inc("own_text_dropped.h") +
            "\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n  CERASTES_CHECK(v == 3);\n  return 0;\n}\n")


TWO = "refused because two readings of the literal differ in a directive line (record 0076 item 25, \"One reading\"): "

neg("own_text_literal_hides_comment", "c",
    TWO + "`0'$ /* '` on a `#define` line is a literal in one and a comment's opener in the other, which hides the `#include` below",
    a=hidden("", "#define OWN_TEXT_UNSEEN_Q 0'$ /* '\n", at_include=True), b=hidden_b())

neg("own_text_raw_string_hides_comment", "cpp",
    "a raw string literal on a `#define` line holds a comment's opener",
    a=hidden("", '#define OWN_TEXT_UNSEEN_STR R"(" /* )"\n'), b=hidden_b())

neg("own_text_skipped_literal_hides_comment", "c",
    TWO + "the same literal on a `#elif` line that no one evaluates",
    a=hidden("", f"#if 1\n#elif 0'$ /* '\n#endif  {MARK}\n"), b=hidden_b())

# ---------------------------------------------------------------- 21. a false include from a reading no compiler has (re-read H-R)
def false_b(headers, value):
    return (ATTR + "".join(inc(h) for h in headers) + "\nint use(void)\n    CERASTES_ENSURES(r, r == " + str(value) + ");\n\n"
            "int use(void)\n{\n  return cap();\n}\n\nint main(void)\n{\n  int k = use();\n"
            f"  return k == {value} ? 0 : 1;\n}}\n")


FOUR = "\nint cap(void)\n{\n  return 4;\n}\n"
ODD = "#define OWN_TEXT_UNSEEN_Q 0'$' /* '\n"

neg("own_text_false_include_define", "c",
    TWO + "in one, `# /*/` is a directive whose comment runs to the true include, which then stands below a `#define`",
    a=ATTR + ODD + f"# /*/  {MARK}\n#define OWN_TEXT_CONFIG_CAP 4\n"
      '# /* x */ include "../headers/own_text_configurable.h"\n' + FOUR,
    b=false_b(["own_text_configurable.h"], 8))

neg("own_text_false_include_undef", "c",
    TWO + "the same with a hidden `#undef` of a header's macro that the next header tests",
    a=ATTR + inc("own_text_push_base.h") + ODD + f"# /*/  {MARK}\n#undef N\n"
      '# /* x */ include "../headers/own_text_ifdef.h"\n' + FOUR,
    b=false_b(["own_text_push_base.h", "own_text_ifdef.h"], 3))

neg("own_text_false_include_call", "c",
    TWO + "the same with a call of this file's macro around an include, which drops the header's contract",
    a=ATTR + "#define OWN_TEXT_DROP(...)\n" + ODD + f"# /*/  {MARK}\nOWN_TEXT_DROP(\n" + inc("own_text_dropped.h") +
      ')\n# /* x */ include "../headers/own_text_only_defines.h"\n' + FOUR,
    b=hidden_b())

neg("own_text_false_include_raw_string", "cpp",
    TWO + "the same where a C++ raw string holds the comment's opener",
    a=ATTR + "#define OWN_TEXT_DROP(...)\n#define OWN_TEXT_UNSEEN_Q 0'$' R\"('\n" + f"# /*  {MARK}\n)\"\nOWN_TEXT_DROP(\n" +
      inc("own_text_dropped.h") + ')\n# /* x */ include "../headers/own_text_only_defines.h"\n' + FOUR,
    b=hidden_b())

# ================================================================ must-verify
API = ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n"
header("own_text_api.h", API)


def pinc(h):
    return f'#include "headers/{h}"\n'


def body_first(value):
    return ("typedef int count_t;\n#define OWN_TEXT_SCALE 2\n\nstruct pair {\n  int a;\n  int b;\n};\n\n"
            "static int doubled(count_t v)\n    CERASTES_REQUIRES(0 <= v && v < 100)\n    CERASTES_ENSURES(r, r == 2 * v);\n"
            "static int doubled(count_t v)\n{\n  return OWN_TEXT_SCALE * v;\n}\n\n"
            "int cap(void)\n{\n  return 3;\n}\n\nint main(void)\n{\n  struct pair p = {0, 0};\n  p.a = doubled(cap());\n"
            f"  CERASTES_CHECK(p.a == {value});\n  return p.b;\n}}\n")


pos("own_text_includes_first", "c",
    "includes first, then anything: a typedef, a macro, a structure, functions",
    pinc("own_text_api.h") + "\n" + body_first(6))
twin("own_text_includes_first_wrong", "c",
     "the caller's `check` of the header's contract is off by one", pinc("own_text_api.h").replace("headers/", "../headers/") +
     "\n" + body_first(7).replace("p.a == 7);", "p.a == 7);  // <- here"), "own_text_includes_first", "check")

pos("own_text_unused_define", "c",
    "a `#define` above the include that no file of the run names or expands",
    "#define OWN_TEXT_LOCAL_SIZE 3\n" + pinc("own_text_api.h") +
    "\nint cap(void)\n{\n  return OWN_TEXT_LOCAL_SIZE;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n"
    "  CERASTES_CHECK(v == 3);\n  return 0;\n}\n")

header("own_text_param.h", ATTR + "\nint twice(int N)\n    CERASTES_REQUIRES(0 <= N && N < 100)\n    CERASTES_ENSURES(r, r == 2 * N);\n")
pos("own_text_define_below", "c",
    "a `#define` below the includes while a header's prototype names a parameter `N`",
    pinc("own_text_param.h") + "\n#define N 16\n\nint twice(int x)\n{\n  return 2 * x;\n}\n\n"
    "int main(void)\n{\n  [[maybe_unused]] int v = twice(N);\n  CERASTES_CHECK(v == 32);\n  return 0;\n}\n")

pos("own_text_system_above", "c",
    "system headers included above the user header",
    "#include <limits.h>\n#include <stddef.h>\n" + pinc("own_text_api.h") +
    "\nint cap(void)\n{\n  return 3;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n"
    "  CERASTES_CHECK(v == 3 && v < INT_MAX);\n  return 0;\n}\n")

pos("own_text_conditional_include", "c",
    "a conditional with an `#error` under it, and the include under a conditional",
    "#\n#ifdef __cplusplus\n#if __cplusplus < 202002L\n#error \"needs C++20\"\n#endif\n#endif\n"
    "#pragma GCC diagnostic push\n#pragma GCC diagnostic pop\n" + pinc("own_text_api.h") +
    "\nint cap(void)\n{\n  return 3;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n"
    "  CERASTES_CHECK(v == 3);\n  return 0;\n}\n")

header("own_text_color_contract.h", ATTR + "\n#define X(a) a,\nenum color {\n" + '#include "own_text_colors.def"\n'
       "};\n#undef X\n\nint first_color(void)\n    CERASTES_ENSURES(r, r == (int)OWN_TEXT_RED);\n")
pos("own_text_x_macro_in_header", "c",
    "an X-macro list that a header configures and includes itself: the way out of 1717",
    pinc("own_text_color_contract.h") +
    "\nint first_color(void)\n{\n  return (int)OWN_TEXT_RED;\n}\n\nint main(void)\n{\n"
    "  [[maybe_unused]] int v = first_color();\n  CERASTES_CHECK(v == 0);\n  return 0;\n}\n")

header("own_text_configurable.h", ATTR + "\n#ifndef OWN_TEXT_CONFIG_CAP\n#define OWN_TEXT_CONFIG_CAP 8\n#endif\n\n"
       "int cap(void)\n    CERASTES_ENSURES(r, r == OWN_TEXT_CONFIG_CAP);\n")
header("own_text_config_wrapper.h", "#define OWN_TEXT_CONFIG_CAP 3\n" + '#include "own_text_configurable.h"\n')
pos("own_text_config_wrapper", "c",
    "a header that holds the configuration macro and then includes the configurable header",
    pinc("own_text_config_wrapper.h") +
    "\nint cap(void)\n{\n  return 3;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n"
    "  CERASTES_CHECK(v == 3);\n  return 0;\n}\n")

header("own_text_extern_c.h", ATTR + "\n#ifdef __cplusplus\nextern \"C\" {\n#endif\n\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n\n"
       "#ifdef __cplusplus\n}\n#endif\n")
def after_header(h, value):
    """A file whose first declaration after the include of `h` begins with `[[`."""
    return (pinc(h) + "\n[[maybe_unused]] static int helper(void)\n{\n  return 0;\n}\n\nint cap(void)\n{\n"
            f"  return {value};\n}}\n\nint main(void)\n{{\n  [[maybe_unused]] int v = cap();\n"
            f"  CERASTES_CHECK(v == {value});\n  return 0;\n}}\n")


pos("own_text_extern_c_header", "c",
    "a header whose text stands in `extern \"C\" {` under `#ifdef __cplusplus`, and `[[` follows it",
    after_header("own_text_extern_c.h", 3))

header("own_text_only_defines.h", "#define OWN_TEXT_LAST 1\n")
pos("own_text_last_header_defines", "c",
    "the last header holds only `#define`s",
    pinc("own_text_api.h") + after_header("own_text_only_defines.h", 3))

header("own_text_body_end.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n\nstatic inline int own_text_one(void)\n"
       "    CERASTES_ENSURES(r, r == 1)\n{\n  return 1;\n}\n")
pos("own_text_last_header_body", "c",
    "the last header ends in a function body, and `[[` follows it",
    after_header("own_text_body_end.h", 3))

header("own_text_namespace_end.h", ATTR + "\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n\nnamespace own_text_ns {\n"
       "inline constexpr int one = 1;\n}\n")
pos("own_text_last_header_namespace", "cpp",
    "the last header ends in the `}` of a namespace, and `[[` follows it",
    after_header("own_text_namespace_end.h", 3))

pos("own_text_using_below", "cpp",
    "`using namespace std;` below the includes",
    "#include <cstddef>\n" + pinc("own_text_api.h") +
    "\nusing namespace std;\n\nint cap(void)\n{\n  return 3;\n}\n\nint main()\n{\n  [[maybe_unused]] size_t n = 3;\n"
    "  [[maybe_unused]] int v = cap();\n  CERASTES_CHECK(v == 3);\n  return 0;\n}\n")

pos("own_text_gnu_source_no_user_header", "c",
    "a feature-test macro in a file that includes no user header: unchanged",
    "#define _GNU_SOURCE\n#include <limits.h>\n#include <cerastes.h>\n\nint cap(void)\n    CERASTES_ENSURES(r, r == PATH_MAX)\n"
    "{\n  return PATH_MAX;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n  CERASTES_CHECK(v == 4096);\n  return 0;\n}\n",
    mode="c23", c_only="C++ always defines _GNU_SOURCE, so the macro above is another program there")


header("own_text_alias.h", ATTR + "#define OWN_TEXT_ENSURES CERASTES_ENSURES\n\nint cap(void)\n    CERASTES_ENSURES(r, r == 3);\n")
pos("own_text_alias_in_c_file", "c",
    "a header's alias of a contract macro, used in this file below the includes",
    pinc("own_text_alias.h") +
    "\nint twice(void)\n    OWN_TEXT_ENSURES(r, r == 6);\n\nint twice(void)\n{\n  return 2 * cap();\n}\n\n"
    "int cap(void)\n{\n  return 3;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = twice();\n"
    "  CERASTES_CHECK(v == 6);\n  return 0;\n}\n")

header("own_text_alias_base.h", ATTR + "#define OWN_TEXT_API_ENSURES CERASTES_ENSURES\n")
header("own_text_alias_user.h", '#include "own_text_alias_base.h"\n\nint cap(void)\n    OWN_TEXT_API_ENSURES(r, r == 3);\n')
pos("own_text_alias_across_headers", "c",
    "a contract macro's alias defined in one header and used in another",
    pinc("own_text_alias_user.h") +
    "\nint cap(void)\n{\n  return 3;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n"
    "  CERASTES_CHECK(v == 3);\n  return 0;\n}\n")

header("own_text_feature.h", "#define _GNU_SOURCE\n")
header("own_text_path_bound.h", ATTR + "#include <limits.h>\n\nint cap(void)\n    CERASTES_ENSURES(r, r == PATH_MAX);\n")
pos("own_text_feature_header", "c",
    "a feature-test macro in a header that the file includes first: the way out of a macro above a user header",
    pinc("own_text_feature.h") + pinc("own_text_path_bound.h") +
    "\nint cap(void)\n{\n  return PATH_MAX;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n"
    "  CERASTES_CHECK(v == 4096);\n  return 0;\n}\n",
    mode="c23", c_only="C++ always defines _GNU_SOURCE")

pos("own_text_system_name_below", "c",
    "a `#define` of a name that a system header holds, written below the includes: the way out",
    "#include <string.h>\n" + pinc("own_text_api.h") +
    "#define N 3\n\nint cap(void)\n{\n  return N;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n"
    "  CERASTES_CHECK(v == 3);\n  return 0;\n}\n",
    mode="c23", c_only="the must-fail side is C only")

def literal_above(define):
    return (ATTR + define + pinc("own_text_api.h") +
            "\nint cap(void)\n{\n  return 3;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n"
            "  CERASTES_CHECK(v == 3);\n  return 0;\n}\n// */\n")


pos("own_text_literal_in_define", "c",
    "a character literal that holds a comment's opener, on a `#define` line above the include: nothing else stands there",
    literal_above("#define OWN_TEXT_UNSEEN_Q '/*'\n"))

pos("own_text_literal_after_blank", "c",
    "a blank between the number and the quote, the way out of a line that reads in two ways: every reading sees one literal",
    literal_above("#define OWN_TEXT_UNSEEN_Q 0 '$ /* '\n"))


def above(text, check):
    """`text` above the include of a user header, `check` in main."""
    return (ATTR + text + pinc("own_text_api.h") + "\nint cap(void)\n{\n  return 3;\n}\n\nint main(void)\n{\n"
            f"  [[maybe_unused]] int v = cap();\n  CERASTES_CHECK(v == 3{check});\n  return 0;\n}}\n")


pos("own_text_digit_separator", "c",
    "a number with digit separators on a `#define` line above the include",
    above("#define OWN_TEXT_BIG 1'000'000\n", " && OWN_TEXT_BIG == 1000000"))

pos("own_text_apostrophe_comment", "c",
    "apostrophes above the include, in comments and in an `#error` line that no one reaches",
    above("// this file's own header doesn't need more than the first line\n/* it's a user's header */\n"
          "#if 0\n#error it's the user's\n#endif\n", ""))

pos("own_text_quote_literals", "c",
    "a quote and a double quote as character literals on `#define` lines above the include",
    above("#define OWN_TEXT_QUOTE '\\''\n#define OWN_TEXT_DQUOTE '\"'\n",
          " && OWN_TEXT_QUOTE == 39 && OWN_TEXT_DQUOTE == 34"))

pos("own_text_raw_string_in_define", "cpp",
    "a raw string literal that holds a comment's opener, on a `#define` line above the include",
    literal_above('#define OWN_TEXT_UNSEEN_STR R"(" /* )"\n'))

# ---------------------------------------------------------------- writing
def lines_marked(text):
    return [i + 1 for i, line in enumerate(text.split("\n")) if MARK in line]


def with_header(head_lines, body):
    """head_lines() must not depend on their count for the count of lines: compute twice."""
    head = head_lines([])
    n = len(head)
    marked = [m + n for m in lines_marked(body)]
    head = head_lines(marked)
    assert len(head) == n or not marked
    return "\n".join(head) + "\n" + body


def neg_file(e):
    lines = lines_marked(e["a"])
    warned = [(i + 1, "include_next_in_primary_source_file") for i, ln in enumerate(e["a"].split("\n"))
              if ln.startswith("#include_next")]
    # `# /*/` stands inside the comment that the front end reads from the line above
    warned += [(i + 1, "nested_comment") for i, ln in enumerate(e["a"].split("\n")) if ln.startswith("# /*/")]
    head = []
    nlines = len(lines) or 1
    head += [f"// expect: rejected {TAG} @ L0"] * nlines
    head += [f"// expect: frontend-warning {tag} @ L0" for _, tag in warned]
    head.append(f"// mode: {e['mode'] or ('c++20' if e['ext'] == 'cpp' else BOTH)}")
    if e["c_only"]:
        head.append(f"// c-only: {e['c_only']}")
    if e["options"]:
        head.append(f"// verify-options: {e['options']}")
    if e["twin"]:
        head.append(f"// twin: {e['twin']}")
    head.append(f"// Pins: question 842 (record 0076, \"Amended by S18\"): {e['pins']}")
    off = len(head)
    for i, ln in enumerate(lines):
        head[i] = f"// expect: rejected {TAG} @ L{ln + off}"
    for i, (ln, tag) in enumerate(warned):
        head[nlines + i] = f"// expect: frontend-warning {tag} @ L{ln + off}"
    return "\n".join(head) + "\n" + e["a"]


def pos_file(e):
    head = ["// expect: verified", "// expect: native-ok"]
    head.append(f"// mode: {e['mode'] or ('c++20' if e['ext'] == 'cpp' else BOTH)}")
    if e["c_only"]:
        head.append(f"// c-only: {e['c_only']}")
    head.append(f"// Pins: question 842 (record 0076, \"Amended by S18\"): {e['pins']}")
    return "\n".join(head) + "\n" + e["src"]


def twin_file(e):
    head = [f"// expect: error {e['category']} @ L0"]
    head.append(f"// mode: {e['mode'] or ('c++20' if e['ext'] == 'cpp' else BOTH)}")
    head.append(f"// twin: tests/annotations/{e['of']}.{e['ext']}")
    head.append(f"// Pins: question 842 (record 0076, \"Amended by S18\"): {e['pins']}")
    off = len(head)
    head[0] = f"// expect: error {e['category']} @ L{lines_marked(e['src'])[0] + off}"
    return "\n".join(head) + "\n" + e["src"]


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        f.write(text)


# positive -> the rejected test that names it in its `twin:` line (includes_first has its `error` twin above)
TWIN_OF = {
    "own_text_define_contract": "own_text_unused_define.c",
    "own_text_define_pasted": "own_text_define_below.c",
    "own_text_between_includes": "own_text_system_above.c",
    "own_text_define_in_if": "own_text_conditional_include.c",
    "own_text_x_macro": "own_text_x_macro_in_header.c",
    "own_text_define_erasing": "own_text_config_wrapper.c",
    "own_text_include_in_extern_c": "own_text_extern_c_header.c",
    "own_text_using_directive": "own_text_using_below.cpp",
    "own_text_define_guard": "own_text_gnu_source_no_user_header.c",
    "own_text_invocation_around_include": "own_text_alias_in_c_file.c",
    "own_text_define_in_defined_macro": "own_text_alias_across_headers.c",
    "own_text_gnu_source": "own_text_feature_header.c",
    "own_text_system_parameter_name": "own_text_system_name_below.c",
    "own_text_data_include": "own_text_last_header_defines.c",
    "own_text_include_next": "own_text_last_header_body.c",
    "own_text_digraph_include": "own_text_last_header_namespace.cpp",
    "own_text_literal_hides_comment": "own_text_literal_after_blank.c",
    "own_text_false_include_define": "own_text_quote_literals.c",
    "own_text_false_include_undef": "own_text_digit_separator.c",
    "own_text_false_include_call": "own_text_apostrophe_comment.c",
    "own_text_false_include_raw_string": "own_text_raw_string_in_define.cpp",
    "own_text_raw_string_hides_comment": "own_text_raw_string_in_define.cpp",
    "own_text_skipped_literal_hides_comment": "own_text_literal_in_define.c",
    # the way out is below the includes, or above them a `#define` that no file names
    "own_text_define_enumerator": "own_text_define_below.c",
    "own_text_define_pasted_enumerator": "own_text_define_below.c",
    "own_text_computed_include": "own_text_define_below.c",
    "own_text_undef_hides_enumerator": "own_text_define_below.c",
    "own_text_command_line_defined": "own_text_unused_define.c",
    "own_text_name_in_skipped_group": "own_text_unused_define.c",
    # the way out is a header that holds the `#define`
    "own_text_define_bound": "own_text_config_wrapper.c",
    "own_text_define_function_like": "own_text_config_wrapper.c",
    "own_text_define_quiet": "own_text_config_wrapper.c",
    # accepted neighbours: a header's `#define` or contract without a builtin, a conditional or a pragma above
    "own_text_include_level_in_define": "own_text_config_wrapper.c",
    "own_text_base_file": "own_text_config_wrapper.c",
    "own_text_define_in_ifdef": "own_text_conditional_include.c",
    "own_text_push_macro": "own_text_conditional_include.c",
    "own_text_pop_macro": "own_text_conditional_include.c",
    # declarations of this file's own stand below the includes
    "own_text_typedef": "own_text_includes_first.c",
    "own_text_struct": "own_text_includes_first.c",
    "own_text_include_in_function": "own_text_includes_first.c",
    "own_text_include_level": "own_text_includes_first.c",
    "own_text_self": "own_text_includes_first.c",
    "own_text_self_include": "own_text_includes_first.c",
    "own_text_using_declaration": "own_text_using_below.cpp",
    "own_text_namespace_alias": "own_text_using_below.cpp",
    "own_text_type_alias_qualifier": "own_text_using_below.cpp",
    # a header that holds a namespace and its constants
    "own_text_include_in_namespace": "own_text_last_header_namespace.cpp",
    "own_text_inline_constexpr": "own_text_last_header_namespace.cpp",
    "own_text_inline_namespace": "own_text_last_header_namespace.cpp",
    # a header that ends what it begins
    "own_text_header_ends_inside": "own_text_last_header_body.c",
    "own_text_header_ends_inside_initializer": "own_text_last_header_body.c",
    "own_text_header_ends_in_brace": "own_text_last_header_body.c",
    "own_text_header_ends_in_digraph": "own_text_last_header_body.c",
    "own_text_macro_over_end": "own_text_last_header_body.c",
    "own_text_header_ends_inside_skipped": "own_text_extern_c_header.c",
    "own_text_header_ends_without_semicolon": "own_text_last_header_defines.c",
    "own_text_macro_over_two_headers": "own_text_alias_across_headers.c",
}


def main():
    names = {e["name"] for e in NEG}
    positives = {f"{e['name']}.{e['ext']}" for e in POS}
    assert set(TWIN_OF) <= names and set(TWIN_OF.values()) == positives
    assert set(TWIN_OF) == names
    for e in NEG:
        if e["name"] in TWIN_OF:
            e["twin"] = f"tests/annotations/{TWIN_OF[e['name']]}"
    for d in (DRAFT, PAIRS):
        if os.path.isdir(d):
            shutil.rmtree(d)
    for name, body in HEADERS.items():
        write(os.path.join(DRAFT, "headers", name), body)
    for e in NEG:
        write(os.path.join(DRAFT, "negative", f"{e['name']}.{e['ext']}"), neg_file(e))
        if e["b"] is not None:
            mode = e["mode"] or ("c++20" if e["ext"] == "cpp" else BOTH)
            head = [f"// mode: {mode}"]
            if e["options"]:
                head.append(f"// verify-options: {e['options']}")
            write(os.path.join(PAIRS, "negative", f"{e['name']}.{e['ext']}"), "\n".join(head) + "\n" + e["b"])
    # a copy, not a link: a header that includes the primary file must find the pair's own
    shutil.copytree(os.path.join(DRAFT, "headers"), os.path.join(PAIRS, "headers"))
    # included by a `b` file only: not for tests/, where a helper no test includes is an orphan
    os.remove(os.path.join(DRAFT, "headers", "own_text_level_wrapper.h"))
    for e in POS:
        write(os.path.join(DRAFT, f"{e['name']}.{e['ext']}"), pos_file(e))
    for e in TWINS:
        write(os.path.join(DRAFT, "negative", f"{e['name']}.{e['ext']}"), twin_file(e))
    print(len(NEG), "negatives,", len(POS), "positives,", len(TWINS), "twins,", len(HEADERS), "headers")


if __name__ == "__main__":
    main()
