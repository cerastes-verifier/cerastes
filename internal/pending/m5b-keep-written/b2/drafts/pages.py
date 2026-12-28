"""pages.py <c7|2029|2034|commit3> : the page edits of one commit (verifying.adoc of W).  Run from W's root after the merge."""
import sys
from pathlib import Path
P = Path("doc/modules/ROOT/pages/verifying.adoc")
t = P.read_text()
def sub(a, b):
    global t
    assert t.count(a) == 1, (t.count(a), a[:80])
    t = t.replace(a, b)
what = sys.argv[1]
if what == "c7":
    sub("A header that is a link to `/dev/null`, to blank it out, is read as empty by a compiler; cerastes passes it by and reads\nthe system's header of that name. Use an empty file instead.",
        "A header that is a link to `/dev/null`, to blank it out, is read as empty, as a compiler reads it. A header that is there and\ncannot be opened, or that is another device or a pipe, is an error.")
    A = Path("doc/modules/ROOT/pages/annotations.adoc")
    s = A.read_text()
    old = "position, so you may rename them. A declaration without a contract has the\nfunction's contract.\n"
    assert s.count(old) == 1
    s = s.replace(old, old + "\nTwo contracts count as the same where they differ only in how a number is written (`r \\<= 100` and\n`r \\<= 0x64`). Each text is still looked at on its own, because a compiler could give a constant another value than\ncerastes does. A contract that you write a second time may therefore not name anything of the pass:[C++] library\n(`std::size_t` too), a member of a template's instance, or a builtin such as `offsetof`: write such a contract\nonce, on the first declaration.\n")
    A.write_text(s)
    start = t.index("*Known gap: a wrong program can be reported as verified.* The type of what stands under `sizeof`")
    end = t.index("*Known gap: a wrong program can be reported as verified* (pass:[C++]). A string or a character that touches")
    t = t[:start] + t[end:]
    sub("* *`+_Generic+` in C.*",
        "+\n*Known gap: a wrong program can be reported as verified.* GCC and Clang each bring copies of their own of some headers (`<stddef.h>`, `<limits.h>`, `<stdatomic.h>`, `<cpuid.h>`, `<xmmintrin.h>` and others), and cerastes reads those of Clang. A name that only one of the two copies defines (`+#ifdef _SIZE_T_DEFINED+` behind `<stdlib.h>`), or a constant that differs (`bit_PKU` is 4 in the one and 8 in the other, `+_MM_ROUND_MASK+` is `unsigned` in the one and `int` in the other), can mean something else in a program that GCC builds. And in pass:[C++] a header of the library can bring in functions of the C library that the other library's does not: a function of yours with such a name (`toupper`, `labs`) may lose a call to it. Verify with the library that your build uses (`--stdlib=`). A third gap concerns clang alone: in pass:[C++] it keeps `+__attribute__((noreturn))+` in a function's type, and GCC and cerastes do not, so a type that a library template picks by comparing such a function's type (the system's `abort` has the attribute) can be another one in clang's build.\n* *`+_Generic+` in C.*")
    sub("so it is rejected where its value is used, whatever it picks (under `sizeof` it is not: see the known gap above).",
        "so it is rejected, whatever it picks, under `sizeof` too.")
    sub("* *The size of a class of the pass:[C++] library* (`sizeof(std::string)`",
        """* *The type of what stands under `sizeof`, `+__typeof__+` or `decltype`.* Nobody runs that expression: what counts is the type that a compiler gives it, and compilers do not always agree. `+sizeof(*(1 ? (void *)(0 && a) : p))+` is 4 for
  cerastes's front end and 1 for GCC and Clang, which do not take `0 && a` for a null pointer. cerastes accepts what all three read alike: names, members, elements, `*p`, `&x`, functions, literals, arithmetic, comparisons, `?:` over arms of one type, a cast, a compound literal,
  and under `+__typeof__+` and `decltype` a call of a function that you declared. Rejected there:
** `+_Generic+`, `+__builtin_choose_expr+` and the other builtins, a comma, a bit-field;
** `?:` with a null pointer that is not written as `0`, `NULL`, `nullptr` or `(void *)0`;
** `+_Alignof+` of an expression (GCC and Clang give the object's own alignment, and not always the same): write the type; and of a function type (4 for Clang, 1 for GCC);
** in C, `sizeof` of an `_Atomic` type (Clang pads an atomic structure, GCC does not), and a function of `<tgmath.h>`, whose type depends on its argument;
** in C, `+__typeof__+` of a place that is `const`, unless it is a plain name: `+__typeof__(*p) x+` over a `const int *p` makes a `const` object in your program and an ordinary one in cerastes's front end. Write the type;
** in C, `+__typeof__+` of an operator over an enumeration (`+__typeof__(-e)+`) and of an element of a `u8` string;
** in pass:[C++], `+decltype(__extension__ x)+`, which is a reference for GCC and Clang, and the underlying type of an enumeration of the library, `std::underlying_type_t<std::memory_order>`: it is `unsigned` in pass:[libc++] and `int` in pass:[libstdc++].
* *A type's name in front of empty braces* (pass:[C++]): `T{}`, unless `T` is a fundamental type (`int{}`), an enumeration, a class, or a plain typedef in your files that leads to one of these or to a pointer (`typedef struct Node Node_t; Node_t{}`). cerastes's front end keeps no trace of the name, and `std::conditional_t<..., int, long>{}` could be either type; so `std::size_t{}` is rejected too, in ordinary code as well as under `decltype`. Write `T(0)` for a number and `T x{};` for an object. The name alone decides, so a class of yours that is named like a typedef of a library header you include (`iterator`, `value_type`) is rejected there too: write `iterator i = {};`.
* *The size of a class of the pass:[C++] library* (`sizeof(std::string)`""")
elif what == "2029":
    start = t.index("*Known gap: a wrong program can be reported as verified* (pass:[C++]). A string or a character that touches")
    end = t.index("+\n*Known gap: a wrong program can be reported as verified.* GCC and Clang each bring", start)
    head = t[:start]
    assert head.endswith("+\n")
    t = head[:-2] + t[end:]
    sub("* in pass:[C++], `#elifdef` and `#elifndef`: GCC does not know them",
        """* in pass:[C++], a name right after the closing quote of a string or a character, unless it begins with one `+_+`: `+"%"PRId64+`. GCC ends the string there where the name is a macro, and expands it (`-Wliteral-suffix`); cerastes's front end reads
  one string with a suffix. Put a space between them: `+"%" PRId64+`. The rule reads skipped groups too, so that a line of prose with two apostrophes in an `#if 0` group (`it's the caller's job`) is rejected: make it a comment; `+using std::literals::operator""sv;+` is rejected too;
* in pass:[C++], a raw string literal that goes on over the end of its line on a directive's line, `#define` above all: the front end counts its characters otherwise. Write it on one line, or outside the macro;
* in pass:[C++], a raw string literal in which blanks stand between a backslash and the end of the line: remove the blanks or the backslash;
* a byte that is not valid UTF-8 in a string or character literal, as in a file saved as Latin-1: save the file as UTF-8, or write the byte as `+\\xE9+`;
* in pass:[C++], `#elifdef` and `#elifndef`: GCC does not know them""")
    sub("One written on a system header's own\n  `#if` or `#elif` line is rejected at your `#include` of that header, whether you use what the line decides or not;",
        "One written on a system header's own\n  `#if` or `#elif` line is rejected at your `#include` of that header, whether you use what the line decides or not;\n* in pass:[C++], such a number in ordinary code too, as it stands after the macros are expanded: from 2^63^ on, decimal without a `u`, or with the suffix `z`. GCC gives `9223372036854775808` a type of 128 bits, Clang one of 64. Write `9223372036854775808u`; `UINT64_C(9223372036854775808)` is accepted;")
elif what == "2034":
    sub("The word `+__generic+`, a selection by type that only cerastes's front end knows.",
        "The word `+__generic+`, a selection by type that only cerastes's front end knows, and the words `+__real__+` and `+__imag__+` (complex numbers are not supported, and over an `int` the front end drops the word, which changes what `+decltype(__real__ x)+` means).")
elif what == "commit3":
    sub("`sizeof` and arithmetic\n  over these, wherever the array type stands;",
        "`sizeof` and arithmetic\n  over these, wherever the array type stands (under `sizeof` a call of a function of yours may stand, `+int b[sizeof(f(1)) / sizeof(int)];+`, if the program declares only one function of that name, with its return type written out, and includes no header of the pass:[C++] library, of which `<stdlib.h>` and `<cstddef>` are two there);")
    sub("* *Preprocessor:* `+__COUNTER__+`",
        "* *An overloaded function called with a zero that is not written as `0`* (pass:[C++]): `g(int{}, 1)` or `g((long)0, 1)`, where one `g` takes a pointer. Compilers disagree which zeros are null pointers, and so which `g` is called: write `0` or `nullptr`. For the same reason a string literal where one `g` takes a `char *` that is not `const`, and a braced list that builds a structure (`g({1, 2})`), are rejected for an overloaded function: give the argument a name first.\n* *Preprocessor:* `+__COUNTER__+`")
    sub("or of anything in which a macro is expanded, on the library and on the compiler.",
        "or of anything in which a macro is expanded, on the library and on the compiler. Two forms are rejected there although every compiler agrees: a raw string literal that goes on over the end of its line, and a macro's string that is split by a backslash at a line's end.")
    sub(" One that names an enumerator of a system header\n(`IPPROTO_TCP == 6`) is rejected in this version.",
        " The same holds for one that names\nan enumerator of a system header (`IPPROTO_TCP == 6`).")
else:
    raise SystemExit("unknown part: " + what)
P.write_text(t)
