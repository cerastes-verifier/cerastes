#!/usr/bin/env python3
"""Writes the fork's tests of the field (record 0084) from one case table.

python3 gen_field.py <dir>    writes the tests below <dir> (F/tests/tests/changes)
The names of the field and of its values are in NAMES alone.
"""
import pathlib
import sys

NAMES = {
    "@F@": "origin",               # the label that il_display prints (a_constant.origin)
    "@LIT@": "cno_literal",         # value 1
    "@ZERO@": "cno_empty_initializer",  # value 2
    "@ENUM@": "cno_enumerator",     # value 3
}

FIELDS = ("source_corresp/name, type, orig_type, expr, nullptr_keyword, null_keyword,\n"
          "  is_compound_literal, is_named_constant_definition, @F@, kind, integer_value, float_value, value,\n"
          "  first_constant, last_constant")

HEADER_RE = r"^(?:file|func)-scope constant#\d+\n"
IN_RECORD = r"(?:[^\n]+\n)*?"


def has(line):
    return f"(?={IN_RECORD}{line})"


def lacks(line):
    return f"(?!{IN_RECORD}{line})"


def sel(int_=None, type_=None, float_=None, str_=None, name=None, flag=None, agg=None, kind=None, scope=None,
        use=False, definition=False):
    """What picks the records of a case: (header regex, list of lookaheads)."""
    head = HEADER_RE if scope is None else rf"^{scope}-scope constant#\d+\n"
    looks = []
    if int_ is not None:
        looks.append(has(rf"integer_value:\s+{int_}\n"))
    if type_ is not None:
        looks.append(has(rf"type:\s+(?:file|func)-scope type#\d+: {type_}\n"))
    if float_ is not None:
        looks.append(has(rf"float_value:\s+\({float_}\)\n"))
    if str_ is not None:
        looks.append(has(rf"value:\s+\"{str_}\"\n"))
    if name is not None:
        looks.append(has(rf"\s*name:[^\n]*\"{name}\"\n"))
    if flag is not None:
        looks.append(has(rf"{flag}:\s+TRUE\n"))
    if agg is not None:
        looks.append(has(r"kind:\s+ck_aggregate\n"))
        looks.append(has(rf"first_constant:\s+(?:file|func)-scope constant#\d+: {agg}\n"))
    if kind is not None:
        looks.append(has(rf"kind:\s+{kind}\n"))
    if use:
        looks.append(lacks(r"is_named_constant_definition:"))
    if definition:
        looks.append(has(r"is_named_constant_definition:"))
    return head, looks


def field(value=None):
    return has(r"@F@:" + ("" if value is None else rf"\s+{value}\n"))


def regexes(case):
    """The match_regex lines of one case."""
    expect, (head, looks) = case
    body = "".join(looks)
    record = rf"(?:[^\n]+\n)+"
    if expect in ("LIT", "ZERO", "ENUM"):
        return [f"{head}{field('@' + expect + '@')}{body}{record}"]
    if expect == "BARE":
        # there is such a record, and it holds no value of the field
        return [f"{head}{lacks(r'@F@:')}{body}{record}"]
    assert expect == "NONE", expect
    # the record exists, and no such record holds a value of the field
    return [f"{head}{body}{record}", rf"\A(?![\s\S]*?{head}{field()}{body})"]


# M4: no constant holds an expression and a value of the field
BOTH = rf"\A(?![\s\S]*?{HEADER_RE}{field()}{has(r'expr:')})"


class Test:
    def __init__(self, name, options, remark, lines, require=(), header_files=None, names=True, scopes=None):
        self.name = name
        self.options = options
        self.remark = remark
        self.lines = lines              # [(source line, [(expect, selector), ...])]
        self.require = require
        self.names = names
        self.scopes = scopes or ("file-scope constant", "func-scope constant")
        self.header_files = header_files or {}

    def text(self):
        out = ["//type:fp", f"//options:{self.options}", "//options_all:--il_display --no_il_lowering",
               "//filter:edg-il-filter",
               f"//remark:[GH #?] {self.remark}"]
        # --no_il_lowering needs a lowering configuration; where lowering records no backing expressions, the IL differs
        out += [f"//require:{r}" for r in ("DO_IL_LOWERING 1", "RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1", *self.require)]
        out += [f"//source_files:{n}" for n in self.header_files]
        rx = []
        body = []
        for src, cases in self.lines:
            body.append(src)
            for case in cases:
                for r in regexes(case):
                    if r not in rx:
                        rx.append(r)
        rx.append(BOTH)
        out.append(f"//cases:{len(self.options.split(':'))}")
        out += [f"//match_regex:{r}" for r in rx]
        out.append("// 12/27/26  [GH #?]")
        out.append("//")
        out += body
        out.append("")
        out.append("/* @filter")
        for rule in self.scopes:
            out.append(rule)
            out.append(f"  {FIELDS if self.names else FIELDS.replace('source_corresp/name, ', '')}")
        out.append(" */")
        text = "\n".join(out) + "\n"
        for k, v in NAMES.items():
            text = text.replace(k, v)
        return text


def c(src, *cases):
    return (src, list(cases))


L, Z, E, N, B = "LIT", "ZERO", "ENUM", "NONE", "BARE"

# cerastes runs the clang emulation; the GNU one is the other that has these forms
CXX = "--c++20 --gnu_version=150000:--c++20 --clang_version=210108"
CC = "--c23 --gnu_version=150000:--c23 --clang_version=210108"
NOBACKING = ("BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG 0",)

# ---------------------------------------------------------------------------------------------------------------------
birth = Test(
    "GH-constant-origin-birth/test.mft.cpp", CXX, "The origin of a constant: a literal as written",
    [
        c("// A constant that was written as one literal holds the value \"a literal\";"),
        c("// every other one holds none (the display prints it only when it has one)."),
        c("// Where no backing expression is recorded (a template argument outside a"),
        c("// template) the field stands alone."),
        c("#include \"pre.h\""),
        c("template<auto N> struct A {};"),
        c("template<long N> struct Lg {};"),
        c("template<unsigned N> struct U {};"),
        c("template<decltype(sizeof 0) N> struct Sz {};"),
        c("template<int N> struct I {};"),
        c("#define M1008 1008"),
        c("#define ID(x) x"),
        c("#define NEST(x) ID(x)"),
        c("#define PASTE(a, b) a##b"),
        c("A<1001> a1001;          // Table O: a number", (L, sel(int_="1001"))),
        c("A<(1002)> a1002;        // Table O: parentheses", (L, sel(int_="1002"))),
        c("A<((1003))> a1003;", (L, sel(int_="1003"))),
        c("A<(M1008)> a1008;       // a literal that a macro gives", (L, sel(int_="1008"))),
        c("A<ID(1009)> a1009;      // a macro's argument", (L, sel(int_="1009"))),
        c("A<NEST(1010)> a1010;    // nested macros", (L, sel(int_="1010"))),
        c("A<PASTE(10, 11)> a1011; // a pasted token", (L, sel(int_="1011"))),
        c("A<FROM_HEADER> h;       // a literal of a macro of a header", (L, sel(int_="1014"))),
        c("A<__cplusplus> cpp;      // a predefined macro's number", (L, sel(int_="202002L"))),
        c("A<u'\\x404'> c16;        // a character literal", (L, sel(int_="1028U", type_="char16_t"))),
        c("A<true> t;              // a keyword", (L, sel(int_="1", type_="bool"))),
        c("A<1.5> fl;              // a floating literal", (L, sel(float_=r"1\.5"))),
        c("A<nullptr> np;          // nullptr", (L, sel(flag="nullptr_keyword"))),
        c("A<__null> nl;           // __null", (L, sel(flag="null_keyword"))),
        c("// The parenthesis that an operator traps is the operand's own: the literal"),
        c("// still stands as written."),
        c("int sz1 = sizeof((1054));", (L, sel(int_="1054"))),
        c("int sz2 = sizeof (((1058)));", (L, sel(int_="1058"))),
        c("int al1 = alignof((1055));", (L, sel(int_="1055"))),
        c("int al2 = __alignof__((1056));", (L, sel(int_="1056"))),
        c("__typeof__((1059)) tof = 1;", (L, sel(int_="1059"))),
        c("// M5: the two conversions that carry \"a literal\" (the implicit conversion"),
        c("// that records only the original type, and the value is unchanged)."),
        c("Lg<1017> l1017;         // to long", (L, sel(int_="1017L"))),
        c("U<1018> u1018;          // to unsigned", (L, sel(int_="1018U"))),
        c("Sz<1019> z1019;         // to the type of sizeof", (L, sel(int_="1019UL"))),
        c("I<u'\\x405'> i1029;      // a character literal to int", (L, sel(int_="1029", type_="int"))),
        c("Lg<4294967295u> big;    // the same value in the signed type", (L, sel(int_="4294967295L"))),
        c("Lg<'\\xff'> minus;       // the same value, the sign too", (L, sel(int_="-1L"))),
        c("// M5: the conversion of an enumerator's literal initializer to a fixed type"),
        c("enum class G : unsigned char { R1023 = 201 };", (L, sel(name="R1023", definition=True))),
        c("enum Xx : int { C1024 = '\\xfe' };", (L, sel(name="C1024", definition=True))),
        c("enum Yy : long { D1025 = 4294967294u };", (L, sel(name="D1025", definition=True))),
        c("enum Xf : int { C1051 = '\\xff' };         // the same value, the sign too", (L, sel(name="C1051", definition=True))),
        c("enum Yf : unsigned { D1052 = 4294967295u };", (L, sel(name="D1052", definition=True))),
        c("enum Yg : long { D1053 = 4294967295u };", (L, sel(name="D1053", definition=True))),
        c("// Table O: an enumeration without a fixed type"),
        c("enum { E1021 = 1021 };", (L, sel(name="E1021", definition=True))),
        c("enum : unsigned { U1022 = 1022u };", (L, sel(name="U1022", definition=True))),
        c("enum { TAB = '\\t' };", (L, sel(name="TAB", definition=True))),
        c("// Table O: an enumerator without '=' is made by increment; an expression"),
        c("// is kept for the others: none of them is vouched for as a literal."),
        c("enum { A1046 = 1046, B1047 };", (L, sel(name="A1046", definition=True)),
          (N, sel(name="B1047", definition=True))),
        c("enum { H1048 = A1046 };", (N, sel(name="H1048", definition=True))),
        c("enum { G1049 = -1049 };", (N, sel(name="G1049", definition=True))),
        c("// Table O: the braced list that was written, and the zero it leaves"),
        c("struct P { int a; int b; };"),
        c("void lists() {"),
        c("  P p = {1039, 1040};", (L, sel(agg="1039")), (L, sel(int_="1039")), (L, sel(int_="1040"))),
        c("  int arr[] = {1041};", (L, sel(agg="1041")), (L, sel(int_="1041"))),
        c("  int x{1030};", (L, sel(int_="1030"))),
        c("  int y = {1031};", (L, sel(int_="1031"))),
        c("  int z = (int){1032};   // an automatic compound literal", (L, sel(int_="1032", flag="is_compound_literal"))),
        c("  long w = 1033;         // the cast is recorded: M4", (L, sel(int_="1033", type_="int")),
          (N, sel(int_="1033L"))),
        c("}"),
        c("// Table O: strings (a token gave them)"),
        c("#define STR(x) #x"),
        c("void strings() {"),
        c("  const char *s1 = \"str1035\";", (L, sel(str_="str1035"))),
        c("  const char *s2 = \"ab\" \"cd1036\";", (L, sel(str_="abcd1036"))),
        c("  char s3[] = \"x1037\";", (L, sel(str_="x1037"))),
        c("  const char *s4 = STR(1038);", (L, sel(str_="1038"))),
        c("  const char *s5 = __FILE__;", (L, sel(str_=r"[^\"\n]*Test_name\.c"))),
        c("}"),
        c("// Table O: what the lexer or the front end gives, no literal expression"),
        c("[[deprecated(\"dep1043\")]] void dep();", (N, sel(str_="dep1043"))),
        c("void fn1044() { const char *a = __func__; }", (N, sel(str_="fn1044"))),
        c("// __func__ straight after a string literal (the token's constant is reused)"),
        c("void fn1045() {"),
        c("  const char *b = \"x1045\";", (L, sel(str_="x1045"))),
        c("  const char *cc = __func__;", (N, sel(str_="fn1045"))),
        c("}"),
        c("// Table O: a pointer to member"),
        c("struct Q { int n; };"),
        c("int Q::*pm = &Q::n;", (N, sel(kind="ck_ptr_to_member"))),
        c("// Table O: the operand of a user-defined literal"),
        c("constexpr int operator\"\"_w(unsigned long long) { return 1; }"),
        c("int udl = 1050_w;", (N, sel(int_="1050U?L?L?"))),
    ],
    require=NOBACKING, header_files={"pre.h": "#define FROM_HEADER 1014\n"})

# ---------------------------------------------------------------------------------------------------------------------
zero = Test(
    "GH-constant-origin-zero.sft.cpp", CXX, "The origin of a constant: a zero of the front end's own",
    [
        c("// The value of an initialization that writes no value holds \"a zero of the"),
        c("// front end's own\" (Table O); a zero that was written is a literal."),
        c("template<auto N> struct A {};"),
        c("enum class Z01 : int {};"),
        c("enum class Z02 : int {};"),
        c("enum class Z03 : int {};"),
        c("enum class Z04 : int {};"),
        c("enum class Z08 : int {};"),
        c("A<Z03{}> z3;             // T{}: a braced functional cast with no operand", (Z, sel(type_="Z03"))),
        c("A<(Z04{})> z4;           // parentheses keep it", (Z, sel(type_="Z04"))),
        c("void f() {"),
        c("  Z01 a{};               // {} of a scalar", (Z, sel(type_="Z01"))),
        c("  Z02 b = {};", (Z, sel(type_="Z02"))),
        c("  int *p{};              // the zero is converted", (Z, sel(type_=r"int \*"))),
        c("  short s = {};", (Z, sel(type_="short"))),
        c("}"),
        c("struct O07 { int m; int n; };"),
        c("void g() {"),
        c("  O07 p = {};            // an aggregate without members", (Z, sel(type_="O07", kind="ck_aggregate"))),
        c("}"),
        c("struct O08 { Z08 a; int b; };"),
        c("struct O09 { char a = 1 - 1; int b; };"),
        c("void h() {"),
        c("  O08 o = {.b = 1108};   // a member left out before one with an initializer",
          (Z, sel(type_="Z08")), (L, sel(int_="1108")), (L, sel(type_="O08", kind="ck_aggregate"))),
        c("  O09 q = {.b = 1109};   // a member's own initializer, folded to 0: not the front end's zero",
          (N, sel(type_="char")), (L, sel(int_="1109")), (L, sel(type_="O09", kind="ck_aggregate"))),
        c("}"),
        c("int main() {}            // the return that is added to main", (Z, sel(int_="0", type_="int"))),
        c("// Table O: the string of __builtin_FILE is the interpreter's"),
        c("constexpr const char *file = __builtin_FILE();", (N, sel(str_=r"[^\"\n]*Test_name\.c"))),
        c("// Record 0084, M5: a zero and a computed zero of one value are two"),
        c("// constants: neither lends its field to the other (in both orders)."),
        c("template<auto N> struct B {};"),
        c("using LL = long long;"),
        c("A<LL{}> first;           // the front end's zero", (Z, sel(int_="0LL", type_="long long"))),
        c("B<+LL{}> second;         // a computed one", (B, sel(int_="0LL", type_="long long"))),
        c("using UL = unsigned long;"),
        c("B<+UL{}> third;          // the other order", (B, sel(int_="0UL", type_="unsigned long"))),
        c("A<UL{}> fourth;", (Z, sel(int_="0UL", type_="unsigned long"))),
        c("// the same with a literal"),
        c("A<2077> a2077;", (L, sel(int_="2077"))),
        c("B<+2077> b2077;", (B, sel(int_="2077"))),
        c("B<+2078> b2078;          // the other order", (B, sel(int_="2078"))),
        c("A<2078> a2078;", (L, sel(int_="2078"))),
    ],
    require=NOBACKING)

# ---------------------------------------------------------------------------------------------------------------------
operand = Test(
    "GH-constant-origin-operand.sft.cpp", CXX, "The origin of a constant: a copy of an operand is not a literal",
    [
        c("// M5: each grammar form whose result can be an operand's own constant has"),
        c("// none, here where no backing expression is recorded."),
        c("template<auto N> struct A {};"),
        c("A<2001> control;                  // a literal: the field is shown", (L, sel(int_="2001"))),
        c("A<+2002> f01;                     // unary plus", (N, sel(int_="2002"))),
        c("A<(int)2003> f02;                 // a cast, to the same type too", (N, sel(int_="2003"))),
        c("A<static_cast<int>(2004)> f03;    // static_cast", (N, sel(int_="2004"))),
        c("A<int(2005)> f04;                 // a functional cast", (N, sel(int_="2005"))),
        c("A<int{2006}> f05;                 // a braced functional cast with an operand", (N, sel(int_="2006"))),
        c("A<(long)2007> f06;                // a cast that converts", (N, sel(int_="2007L"))),
        c("A<true ? 2008 : 0> f07;           // the conditional operator", (N, sel(int_="2008"))),
        c("A<false ? 0 : 2009> f08;", (N, sel(int_="2009"))),
        c("A<(0, 2010)> f09;                 // the comma operator", (N, sel(int_="2010"))),
        c("A<__real 2011> f10;               // __real", (N, sel(int_="2011"))),
        c("A<__imag 2017LL> f27;             // __imag", (N, sel(int_="0LL", type_="long long"))),
        c("A<__extension__ 2012> f11;        // __extension__", (N, sel(int_="2012"))),
        c("A<__builtin_expect(2013L, 0L)> f12; // a builtin that returns an argument", (N, sel(int_="2013L"))),
        c("A<__builtin_abs(2014)> f13;", (N, sel(int_="2014"))),
        c("A<__builtin_fabs(2015.0)> f14;", (N, sel(float_=r"2015\.0"))),
        c("A<__builtin_ceil(2016.0)> f15;", (N, sel(float_=r"2016\.0"))),
        c("#define ONE2030 2030"),
        c("#define TWO2031 2031"),
        c("#define DIFF2032 2032"),
        c("// A choice inside one macro's text.  The condition is computed here, and such"),
        c("// a choice holds none even without M5's clears."),
        c("#define CHOOSE (ONE2030 == DIFF2032 ? TWO2031 : ONE2030)"),
        c("A<CHOOSE> f16;", (N, sel(int_="2030", type_="int"))),
        c("// M9: the range guard compares the coordinates of the start and of the end that"),
        c("// the configuration records.  With FULLY_RESOLVED_MACRO_POSITIONS it tells the"),
        c("// parts of one macro's text apart (f19); without it, nothing inside one macro"),
        c("// invocation, and then these cases rest on M5 alone."),
        c("#define F (1 ? 2 : 3)"),
        c("A<F> f19;", (N, sel(int_="2", type_="int"))),
        c("// M5 alone in every configuration: the first and the last token come from one"),
        c("// place of one macro's text, and the condition is a literal.  Without M5's"),
        c("// clears this one holds \"a literal\"."),
        c("#define L2050 2050"),
        c("#define LIMIT (L2050 ? L2050 : L2050)"),
        c("A<LIMIT> f28;", (N, sel(int_="2050", type_="int"))),
        c("A<sizeof(char[2034])> f17;        // a fold: not vouched for", (N, sel(int_="2034UL"))),
        c("constexpr int cf() { return 2035; }"),
        c("A<cf()> f18;                      // a constexpr function's result", (N, sel(int_="2035", scope="file"))),
        c("// M5: the value of a named constant, of an element, of a member"),
        c("struct M { int m; };"),
        c("struct S { enum { E = 1000 + 1045 }; static constexpr long s = 1046; };"),
        c("void reads() {"),
        c("  constexpr int n = 2040;"),
        c("  A<n> f20;                       // a named constant", (N, sel(int_="2040", scope="file"))),
        c("  constexpr int arr[] = {2041};"),
        c("  A<arr[0]> f21;                  // an element", (N, sel(int_="2041", scope="file"))),
        c("  constexpr char str[] = \"abc\";"),
        c("  A<str[1]> f22;                  // a character of a string",
          (N, sel(int_="98", type_="char", scope="file"))),
        c("  constexpr M mm{2043};"),
        c("  A<mm.m> f23;                    // a member", (N, sel(int_="2043", scope="file"))),
        c("  constexpr int arr2[] = {2044};"),
        c("  A<*arr2> f24;                   // *p", (N, sel(int_="2044", scope="file"))),
        c("  constexpr S st{};"),
        c("  A<st.E> f25;                    // a member selection of an enumerator",
          (N, sel(int_="2045", scope="file", use=True))),
        c("  A<st.s> f26;                    // and of a static member", (N, sel(int_="1046L", scope="file", use=True))),
        c("}"),
    ],
    require=NOBACKING)

# ---------------------------------------------------------------------------------------------------------------------
zero_operand = Test(
    "GH-constant-origin-zero-operand.sft.cpp", CXX, "The origin of a constant: a copy of an operand is not a zero",
    [
        c("// M5 over an operand that is a zero of the front end's own, T{}."),
        c("template<auto N> struct A {};"),
        c("enum class Z0 : int {};"),
        c("enum class Z1 : int {};"),
        c("enum class Z2 : int {};"),
        c("enum class Z3 : int {};"),
        c("enum class Z4 : int {};"),
        c("enum class Z5 : int {};"),
        c("enum class Z6 : int {};"),
        c("enum class Z11 : int {};"),
        c("A<Z0{}> control;                     // the field is shown", (Z, sel(type_="Z0"))),
        c("A<(Z1{})> f1;                        // parentheses keep it", (Z, sel(type_="Z1"))),
        c("A<Z2(Z2{})> f2;                      // a functional cast", (N, sel(type_="Z2"))),
        c("A<static_cast<Z3>(Z3{})> f3;         // static_cast", (N, sel(type_="Z3"))),
        c("A<true ? Z4{} : Z4{}> f4;            // the conditional operator", (N, sel(type_="Z4"))),
        c("A<(0, Z5{})> f5;                     // the comma operator", (N, sel(type_="Z5"))),
        c("A<__extension__ Z6{}> f6;            // __extension__", (N, sel(type_="Z6"))),
        c("A<+long{}> f7;                       // unary plus", (N, sel(type_="long"))),
        c("A<__real char{}> f8;                 // __real", (N, sel(type_="char"))),
        c("A<__builtin_fabsf(float{})> f9;      // a builtin that returns an argument", (N, sel(type_="float"))),
        c("constexpr bool COND = true;"),
        c("A<COND ? unsigned{} : 1u> f10;       // and a named condition", (N, sel(type_="unsigned int"))),
        c("template<int N> struct S {};"),
        c("S<COND ? int{} : 1> f12;             // and a parameter of another template", (N, sel(type_="int"))),
        c("void g() {"),
        c("  constexpr Z11 k{};"),
        c("  A<k> f11;                          // a named constant", (N, sel(type_="Z11", scope="file"))),
        c("}"),
    ],
    require=NOBACKING)

# ---------------------------------------------------------------------------------------------------------------------
list_operand = Test(
    "GH-constant-origin-list-operand.sft.cpp", CXX, "The origin of a constant: braced lists that a form hands on",
    [
        c("// M4 and M5 clear a container together with its members."),
        c("struct B0 { int m, n; };"),
        c("struct B1 { int m, n; };"),
        c("struct B2 { int m, n; };"),
        c("struct B3 { int m, n; };"),
        c("struct B4 { int m, n; };"),
        c("struct B5 { int m, n; };"),
        c("struct B6 { int m, n; };"),
        c("struct B7 { int m, n; };"),
        c("struct B9 { int m, n; };"),
        c("// A list as a template argument fails closed here.  The range guard (M9) remembers"),
        c("// no range for a list, so the aggregate holds none (its members keep theirs); the"),
        c("// interpreter builds the class value of a temporary argument anew, so neither"),
        c("// the aggregate nor its members holds any."),
        c("template<B0 N> struct C0 {};"),
        c("C0<{2101, 2102}> c0;                // a braced list as the argument",
          (N, sel(agg="2101")), (L, sel(int_="2101")), (L, sel(int_="2102"))),
        c("template<auto N> struct C {};"),
        c("C<B9{2119, 2120}> c9;               // a temporary of a written list as the argument",
          (N, sel(agg="2119")), (N, sel(int_="2119")), (N, sel(int_="2120"))),
        c("// The same lists as an ordinary initializer and as a run-time argument are"),
        c("// the braced list that was written: the aggregate and its members hold one."),
        c("void use0(B0);"),
        c("void use9(B9);"),
        c("void lists() {"),
        c("  B0 l0 = {2121, 2122};", (L, sel(agg="2121")), (L, sel(int_="2121")), (L, sel(int_="2122"))),
        c("  use0({2123, 2124});", (L, sel(agg="2123")), (L, sel(int_="2123")), (L, sel(int_="2124"))),
        c("  B9 l9 = B9{2125, 2126};", (L, sel(agg="2125")), (L, sel(int_="2125")), (L, sel(int_="2126"))),
        c("  use9(B9{2127, 2128});", (L, sel(agg="2127")), (L, sel(int_="2127")), (L, sel(int_="2128"))),
        c("}"),
        c("C<true ? B1{2103, 2104} : B1{1, 2}> c1; // the conditional operator",
          (N, sel(type_="B1", kind="ck_aggregate")), (N, sel(int_="2103")), (N, sel(int_="2104"))),
        c("C<(0, B2{2105, 2106})> c2;          // the comma operator",
          (N, sel(type_="B2", kind="ck_aggregate")), (N, sel(int_="2105")), (N, sel(int_="2106"))),
        c("C<(B3)B3{2107, 2108}> c3;           // a cast",
          (N, sel(type_="B3", kind="ck_aggregate")), (N, sel(int_="2107")), (N, sel(int_="2108"))),
        c("C<static_cast<B4>(B4{2109, 2110})> c4;",
          (N, sel(type_="B4", kind="ck_aggregate")), (N, sel(int_="2109")), (N, sel(int_="2110"))),
        c("C<__extension__ B5{2111, 2112}> c5; // __extension__",
          (N, sel(type_="B5", kind="ck_aggregate")), (N, sel(int_="2111")), (N, sel(int_="2112"))),
        c("struct E6 { B6 s; };"),
        c("void reads() {"),
        c("  constexpr E6 arr[] = {{{1, 2}}, {{2113, 2114}}};"),
        c("  C<arr[sizeof(int) == 4].s> c6;    // a member of an element, arr[COND].s",
          (N, sel(type_="B6", kind="ck_aggregate", scope="file")), (N, sel(int_="2113", scope="file")),
          (N, sel(int_="2114", scope="file"))),
        c("  constexpr B7 k{2115, 2116};"),
        c("  C<k> c7;                          // a named constant",
          (N, sel(type_="(?:const )?B7", kind="ck_aggregate", scope="file")), (N, sel(int_="2115", scope="file")),
          (N, sel(int_="2116", scope="file"))),
        c("}"),
    ],
    require=NOBACKING)

# ---------------------------------------------------------------------------------------------------------------------
enumerator = Test(
    "GH-constant-origin-enum.sft.cpp", CXX, "The origin of a constant: an enumerator as named",
    [
        c("// M1: the copy that a use of an enumerator's name makes, with nothing"),
        c("// applied but parentheses, holds \"an enumerator as named\".  A definition"),
        c("// never does.  The definitions here are computed, so none holds a literal."),
        c("template<auto N> struct A {};"),
        c("enum E01 { V01 = 1500 + 1501 };"),
        c("enum E02 { V02 = 1500 + 1502 };"),
        c("enum E03 { V03 = 1500 + 1503 };"),
        c("enum E04 { V04 = 1500 + 1504 };"),
        c("enum E05 { V05 = 1500 + 1505 };"),
        c("enum E06 { V06 = 1500 + 1506 };"),
        c("enum class E07 { V07 = 1500 + 1507 };"),
        c("struct S08 { enum E08 { V08 = 1500 + 1508 }; };"),
        c("void uses() {"),
        c("  E01 v01 = V01;          // a whole initializer", (E, sel(type_="E01", use=True, scope="func")),
          (N, sel(type_="E01", definition=True))),
        c("  E02 a02[1] = {V02};     // an element", (E, sel(type_="E02", use=True, scope="func"))),
        c("  E03 v03 = V03;"),
        c("  switch (v03) { case V03: break; } // a case label", (E, sel(type_="E03", use=True, scope="func"))),
        c("  E04 v04 = (V04);        // parentheses", (E, sel(type_="E04", use=True, scope="func"))),
        c("}"),
        c("A<V05> a05;               // a template argument", (E, sel(type_="E05", use=True))),
        c("A<(V06)> a06;", (E, sel(type_="E06", use=True))),
        c("A<E07::V07> a07;          // qualified", (E, sel(type_="E07", use=True))),
        c("A<S08::V08> a08;          // a member enumeration", (E, sel(type_=r"S08::E08", use=True))),
        c("// M5: every other form holds no value of the field."),
        c("enum E11 { V11 = 1500 + 1511 };"),
        c("enum E12 { V12 = 1500 + 1512 };"),
        c("enum E13 { V13 = 1500 + 1513 };"),
        c("enum E14 { V14 = 1500 + 1514 };"),
        c("enum E15 { V15 = 1500 + 1515, W15 = 1500 + 1516 };"),
        c("enum E16 { V16 = 1500 + 1517 };"),
        c("enum E17 { V17 = 1500 + 1518 };"),
        c("enum E18 { V18 = 1500 + 1519 };"),
        c("A<+V11> a11;              // unary plus", (N, sel(int_="3011", type_="int"))),
        c("A<(int)V12> a12;          // a cast", (N, sel(int_="3012", type_="int"))),
        c("A<(E13)V13> a13;          // to the same type", (N, sel(type_="E13", use=True))),
        c("A<static_cast<E14>(V14)> a14;", (N, sel(type_="E14", use=True))),
        c("A<true ? V15 : W15> a15;  // the conditional operator", (N, sel(type_="E15", use=True))),
        c("A<(0, V16)> a16;          // the comma operator", (N, sel(type_="E16", use=True))),
        c("A<V17 + 0> a17;           // a computed value", (N, sel(int_="3018", type_="int"))),
        c("enum E21 { V21 = 1500 + 1531 };"),
        c("enum E22 { V22 = 1500 + 1532 };"),
        c("enum E23 { V23 = 1500 + 1533 };"),
        c("A<__extension__ V21> a21;  // __extension__", (N, sel(type_="E21", use=True))),
        c("A<__real V22> a22;         // __real", (N, sel(int_="3032", use=True))),
        c("A<__builtin_expect(V23, 0)> a23; // a builtin that returns an argument", (N, sel(int_="3033L"))),
        c("template<long N> struct Lg {};"),
        c("Lg<V18> a18;              // converted: no literal is carried", (N, sel(int_="3019L"))),
        c("// M5: the value of a template parameter, and of a named constant"),
        c("enum E19 { V19 = 1500 + 1521 };"),
        c("template<E19 N> struct T { A<N> inner; };"),
        c("T<V19> t19;               // T's own argument is the name as written",
          (E, sel(int_="3021", type_="E19", use=True, scope="file")),
          (B, sel(int_="3021", type_="E19", use=True, scope="file"))),
        c("enum E24 { V24 = 1500 + 1524 };"),
        c("void named() {"),
        c("  constexpr E24 k = V24;  // the constant of the definition of k", (E, sel(type_="E24", use=True, scope="func"))),
        c("  A<k> a24;               // the value of a named constant", (N, sel(type_="E24", use=True, scope="file"))),
        c("}"),
        c("// an enumerator made by increment"),
        c("enum E20 { A20 = 1500 + 1525, B20 };", (N, sel(int_="3026", definition=True)),
          (N, sel(int_="3025", definition=True))),
        c("A<B20> a20;", (E, sel(type_="E20", use=True))),
    ],
    require=NOBACKING, names=False)

# ---------------------------------------------------------------------------------------------------------------------
cforms = Test(
    "GH-constant-origin-c.sft.c", CC, "The origin of a constant beside a kept expression, in C",
    [
        c("// C records a backing expression for every constant that is kept, so a"),
        c("// result there has an expression and no field (M4); the literal below it"),
        c("// keeps its own.  The forms of C that C++ lacks are here."),
        c("int q1 = __builtin_choose_expr(1, 7002, 0);", (L, sel(int_="7002"))),
        c("int q2 = _Generic(0, int: 7003);", (L, sel(int_="7003"))),
        c("int q3 = __extension__ 7007;", (L, sel(int_="7007"))),
        c("int q4 = (int)7008;", (L, sel(int_="7008"))),
        c("void f(void) {"),
        c("  int q5 = ({ 7004; });", (L, sel(int_="7004"))),
        c("  int q6 = (0, 7005);", (L, sel(int_="7005"))),
        c("  int q7 = 1 ? 7006 : 0;", (L, sel(int_="7006"))),
        c("  int q8 = +7001;", (L, sel(int_="7001"))),
        c("  int q9 = (int){7009};     // an automatic compound literal keeps the value", (L, sel(int_="7009"))),
        c("  short q10 = {};           // the front end's zero", (Z, sel(int_="0", type_="short"))),
        c("}"),
        c("static int q11 = (int){7010}; // a static compound literal", (N, sel(int_="7010"))),
        c("// The parenthesis that an operator traps is the operand's own."),
        c("int p1 = sizeof((7121));", (L, sel(int_="7121"))),
        c("int p2 = _Alignof((7122));", (L, sel(int_="7122"))),
        c("int p3 = __alignof__((7123));", (L, sel(int_="7123"))),
        c("// A choice between two braced lists: neither aggregate of the choice holds the"),
        c("// field in static storage, and in a function each written list keeps its own."),
        c("struct R { int a; int b; };"),
        c("static struct R r1 = __builtin_choose_expr(1, (struct R){7101, 7102}, (struct R){7103, 7104});",
          (N, sel(agg="7101")), (N, sel(agg="7103"))),
        c("static struct R r2 = _Generic(0, int: (struct R){7105, 7106}, default: (struct R){7107, 7108});",
          (N, sel(agg="7105"))),
        c("void g(void) {"),
        c("  struct R r3 = __builtin_choose_expr(1, (struct R){7111, 7112}, (struct R){7113, 7114});",
          (L, sel(agg="7111")), (L, sel(agg="7113"))),
        c("  struct R r4 = _Generic(0, int: (struct R){7115, 7116}, default: (struct R){7117, 7118});",
          (L, sel(agg="7115"))),
        c("}"),
        c("// M1: every use of an enumerator is converted or recorded in C; the"),
        c("// definition never holds the value \"an enumerator as named\"."),
        c("enum EV { V7012 = 3500 + 3512 };"),
        c("enum EV x12 = V7012;", (N, sel(int_="7012", definition=True))),
        c("char s14[] = \"x7014\";", (L, sel(str_="x7014"))),
        c("char t15[5] = \"y7015\";      // the terminator is dropped in place", (L, sel(str_="y7015"))),
    ])

# ---------------------------------------------------------------------------------------------------------------------
TENS = "#define TEN 7, 7, 7, 7, 7, 7, 7, 7, 7, 7\n#define H TEN, TEN, TEN, TEN, TEN, TEN, TEN, TEN, TEN, TEN"
long_list = Test(
    "GH-constant-origin-long-list.sft.c", CC, "The origin of a constant: the implicit carry in a long static list",
    [
        c("// A list of more than 1000 elements in static storage keeps no backing"),
        c("// expression for an implicit conversion of a literal: the field stands"),
        c("// alone there, and M5 carries it only where the value is unchanged."),
        c(TENS),
        c("#define K H, H, H, H, H, H, H, H, H, H, H"),
        c("#define ZEN 0, 0, 0, 0, 0, 0, 0, 0, 0, 0"),
        c("#define ZH ZEN, ZEN, ZEN, ZEN, ZEN, ZEN, ZEN, ZEN, ZEN, ZEN"),
        c("#define K0 ZH, ZH, ZH, ZH, ZH, ZH, ZH, ZH, ZH, ZH, ZH"),
        c("static unsigned char t1[] = {'\\xfe', 4294967293u, 300, 'a', 1.0, K};",
          (N, sel(int_="254U")), (N, sel(int_="253U")), (N, sel(int_="44U")),
          (L, sel(int_="97U")), (N, sel(int_="1U", type_="unsigned char"))),
        c("static int t2[] = {4294967292u, '\\xfd', 'b', K};",
          (N, sel(int_="-4")), (L, sel(int_="-3")), (L, sel(int_="98"))),
        c("static _Bool t3[] = {2, K0};", (N, sel(int_="1U", type_="bool"))),
        c("static unsigned char t4[] = {'\\xff', 4294967295u, K};", (N, sel(int_="255U"))),
        c("static short t5[] = {4294967295u, K};", (N, sel(int_="-1", type_="short"))),
        c("static unsigned long long t6[] = {'\\xff', K};",
          (N, sel(int_="18446744073709551615ULL"))),
        c("static long long t7[] = {4294967295u, '\\xff', K};",
          (L, sel(int_="4294967295LL")), (L, sel(int_="-1LL"))),
    ], scopes=("file-scope constant[integer_value==254U || integer_value==253U || integer_value==44U || "
               "integer_value==97U || integer_value==1U || integer_value==-4 || integer_value==-3 || "
               "integer_value==98 || integer_value==255U || integer_value==-1 || integer_value==-1LL || "
               "integer_value==18446744073709551615ULL || integer_value==4294967295LL]",))

# ---------------------------------------------------------------------------------------------------------------------
truncated = Test(
    "GH-constant-origin-enum-truncated.sft.cpp", "--c++20 --microsoft:--c++20 --microsoft_version=1930",
    "The origin of a constant: an enumerator truncated in place",
    [
        c("// M5: Microsoft mode truncates a value that does not fit the fixed type, in"),
        c("// place; such an enumerator's definition holds no value of the field, and one"),
        c("// that keeps its value holds \"a literal\"."),
        c("enum T1 : signed char { M1 = 1000 };", (N, sel(name="M1", definition=True))),
        c("enum T2 : unsigned char { M2 = 255, N2 };", (L, sel(name="M2", definition=True)),
          (N, sel(name="N2", definition=True))),
        c("enum T3 : unsigned char { M3 = 201 };", (L, sel(name="M3", definition=True))),
        c("enum T4 : bool { M4 = 5 };", (N, sel(name="M4", definition=True))),
        c("enum T5 : unsigned char { M5 = '\\xff' };", (N, sel(name="M5", definition=True))),
        c("enum T6 : signed char { M6 = 4294967295u };", (N, sel(name="M6", definition=True))),
    ])

TESTS = [birth, zero, operand, zero_operand, list_operand, enumerator, cforms, long_list, truncated]


def main(out):
    out = pathlib.Path(out)
    for t in TESTS:
        path = out / t.name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(t.text())
        for name, content in t.header_files.items():
            (path.parent / name).write_text(content)


if __name__ == "__main__":
    main(sys.argv[1])
